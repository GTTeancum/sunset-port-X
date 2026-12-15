/* Xbox adapter for arcade-lan's private UDP transport interface (BSD-3-Clause).
   The lobby, packets and deterministic game stay in the shared implementation. */
#include "lan_udp.h"

#include <lwip/sockets.h>
#include <nxdk/net.h>
#include <nxdk/configsector.h>
#include <windows.h>

static volatile LONG network_state;  /* 0 not started, 1 starting, 2 ready, -1 unavailable */

static DWORD WINAPI network_thread(LPVOID unused)
{
    (void)unused;
    const nx_net_parameters_t dhcp = { .ipv4_mode = NX_NET_DHCP };
    nxdk_network_config_sector_t config;
    const int result = nxNetInit(nxLoadNetworkConfig(&config) ? NULL : &dhcp);
    InterlockedExchange(&network_state, result == 0 ? 2 : -1);
    return 0;
}

void xbox_lan_network_start(void)
{
    if (InterlockedCompareExchange(&network_state, 1, 0) != 0)
        return;
    HANDLE thread = CreateThread(NULL, 0, network_thread, NULL, 0, NULL);
    if (thread)
        CloseHandle(thread);
    else
        InterlockedExchange(&network_state, -1);
}

const char *xbox_lan_network_problem(void)
{
    return InterlockedCompareExchange(&network_state, 1, 1) == 1
        ? "NETWORK STARTING" : "NO NETWORK";
}

lan_socket lan_udp_open(uint16_t port, bool shared)
{
    struct sockaddr_in address = { 0 };
    unsigned long nonblocking = 1;
    int on = 1;
    (void)shared; /* one game per Xbox; the beacon socket is not shared */
    if (InterlockedCompareExchange(&network_state, 2, 2) != 2)
        return LAN_NO_SOCKET;
    const int sock = lwip_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0)
        return LAN_NO_SOCKET;
    address.sin_len = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    if (lwip_setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on)) != 0 ||
        lwip_ioctl(sock, FIONBIO, &nonblocking) != 0 ||
        lwip_bind(sock, (struct sockaddr *)&address, sizeof(address)) != 0) {
        lwip_close(sock);
        return LAN_NO_SOCKET;
    }
    return (lan_socket)sock;
}

void lan_udp_close(lan_socket sock)
{
    if (sock != LAN_NO_SOCKET)
        lwip_close((int)sock);
}

uint16_t lan_udp_port(lan_socket sock)
{
    struct sockaddr_in address;
    socklen_t len = sizeof(address);
    return sock != LAN_NO_SOCKET && lwip_getsockname((int)sock, (struct sockaddr *)&address, &len) == 0
        ? ntohs(address.sin_port) : 0;
}

bool lan_udp_send(lan_socket sock, lan_address to, const void *data, size_t size)
{
    struct sockaddr_in address = { 0 };
    address.sin_len = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_port = htons(to.port);
    address.sin_addr.s_addr = htonl(to.ip);
    return sock != LAN_NO_SOCKET &&
        lwip_sendto((int)sock, data, size, 0, (const struct sockaddr *)&address, sizeof(address)) == (int)size;
}

size_t lan_udp_receive(lan_socket sock, void *data, size_t room, lan_address *from)
{
    struct sockaddr_in sender;
    socklen_t len = sizeof(sender);
    const int got = sock == LAN_NO_SOCKET ? 0
        : lwip_recvfrom((int)sock, data, room, 0, (struct sockaddr *)&sender, &len);
    if (got <= 0)
        return 0;
    from->ip = ntohl(sender.sin_addr.s_addr);
    from->port = ntohs(sender.sin_port);
    return (size_t)got;
}

bool lan_udp_private(uint32_t ip)
{
    return ip >> 24 == 10u || ip >> 20 == 0xAC1u || ip >> 16 == 0xC0A8u;
}

bool lan_udp_local(uint32_t ip)
{
    return ip >> 24 == 127u || lan_udp_private(ip);
}

bool lan_udp_sweep_range(uint32_t ip, uint32_t mask, uint32_t *first, uint32_t *last)
{
    if (!lan_udp_private(ip))
        return false;
    if (~mask >= 256)
        mask = 0xFFFFFF00u;
    *first = (ip & mask) + 1u;
    *last = (ip | ~mask) - 1u;
    return *first <= *last;
}

void lan_udp_sweep(lan_socket sock, uint16_t port, const void *data, size_t size)
{
    /* Proactively ask for rooms as well as listening to the host's beacons.
     * 27801 is Sunset Riders' seek port (beacon port 27800 + 1).
     * One broadcast, not an address sweep or a second beacon. */
    if (port == 27801u)
        (void)lan_udp_send(sock, (lan_address){ LAN_BROADCAST, port }, data, size);
}
