/* Single-thread cooperative task stacks for nxdk/i386. */
#include "host/tasks.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <hal/debug.h>
#include <windows.h>

enum { STACK_SIZE = 512 * 1024 };
struct host_task { void *sp; void *mem; void (*start)(void); };
static host_task main_task, program_task;
static host_task *current;

__attribute__((naked,noinline)) static void swap_stack(void **old, void *next)
{
    __asm__ volatile (
        "pushl %ebp\n pushl %ebx\n pushl %esi\n pushl %edi\n"
        "subl $8, %esp\n fnstcw (%esp)\n stmxcsr 4(%esp)\n"
        "movl 28(%esp), %eax\n movl 32(%esp), %edx\n"
        "movl %esp, (%eax)\n movl %edx, %esp\n"
        "fldcw (%esp)\n ldmxcsr 4(%esp)\n addl $8, %esp\n"
        "popl %edi\n popl %esi\n popl %ebx\n popl %ebp\n retl\n");
}

host_task *host_task_main(void)
{
    if (!current) current = &main_task;
    return &main_task;
}
host_task *host_task_current(void) { return current; }

static void fail(const char *msg)
{
    debugPrint("%s\n",msg);
    for (;;) Sleep(1000);
}
static void task_entry(void)
{
    current->start();
    fail("Unexpected return from task");
}
host_task *host_task_create(void (*start)(void))
{
    /* Only the game's program uses a task. System Link restarts it after
       program_stop has abandoned the previous stack back on the main task. */
    if (current != &main_task)
        fail("Only the main task may restart the game program");
    host_task *t = &program_task;
    if (!t->mem && !(t->mem = malloc(STACK_SIZE))) fail("Task allocation failed");
    memset(t->mem, 0xad, STACK_SIZE);
    t->start = start;
    uint32_t *sp = (uint32_t *)(((uintptr_t)t->mem + STACK_SIZE) & ~(uintptr_t)15) - 8;
    memset(sp, 0, 8 * sizeof(*sp));
    sp[0] = 0x037f;
    sp[1] = 0x1f80;
    sp[6] = (uintptr_t)task_entry;
    t->sp = sp;
    return t;
}
void host_task_switch(host_task *to)
{
    host_task *from = current;
    if (from == to) return;
    current = to;
    swap_stack(&from->sp, to->sp);
}
