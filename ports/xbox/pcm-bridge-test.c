#include "pcm_bridge.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
int main(void)
{
    enum { N = 20000 };
    static int16_t in[N * 2], one[N * 2], split[N * 2];
    unsigned count, split_count = 0;
    for (int i = 0; i < N * 2; ++i)
        in[i] = (int16_t)((i * 31337) % 65536 - 32768);
    struct pcm_bridge a = {0}, b = {0};
    count = pcm_bridge_convert(&a, in, N, one, N, pcm_bridge_step(4096), 5);
    for (int i = 0; i < N;) {
        unsigned chunk = 1 + ((i * 23) % 1100);
        if (i + chunk > N) chunk = N - i;
        split_count += pcm_bridge_convert(&b, in + i * 2, chunk,
            split + split_count * 2, N - split_count, pcm_bridge_step(4096), 5);
        i += chunk;
    }
    assert(abs((int)count - (int)((N - 1) * (48000.0 * 64 / 3579545))) <= 1);
    assert(split_count == count && a.phase == b.phase);
    assert(!memcmp(one, split, count * 4));
    for (unsigned produced = 934; produced <= 954; produced += 20) {
        int queued = 4096;
        struct pcm_bridge s = {0};
        for (int i = 0; i < 59 * 600; ++i) {
            queued += pcm_bridge_convert(&s, in, produced, one, N, pcm_bridge_step(queued), 5);
            queued -= 811;
            assert(queued > 1200 && queued < 7000);
        }
        printf("10-minute queue simulation (%u generated/frame): final %d frames\n", produced, queued);
    }
    puts("PCM bridge: sample count, phase continuity and bounded clock drift PASS");
}
