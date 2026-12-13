/**
 *    Name:        tasks_check.c
 *    Description: checks the game's tasks (host/tasks.h) on the system it runs on, with no ROM set: two tasks and the
 *                 main one switch between them a thousand times, each keeping its locals, deep in its own stack
 *    Version:     0.1.0
 *    Created:     12-12-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: cc -Iruntime/include tests/tasks/tasks_check.c runtime/src/tasks.c -o tasks_check && ./tasks_check
 *    (the CI runs it in iOS's Simulator: the apps start there with no ROM set, so they never get to a task)
 */
#include "host/tasks.h"

#include <stdint.h>
#include <stdio.h>

#define ROUNDS 1000
#define DEPTH 200

static host_task *main_task, *first, *second;
static int first_rounds, second_rounds, problems;

/* Goes down 'depth' calls with 4 KB of locals each, and switches to 'to' at the bottom; all must be there after */
static double nest(int depth, double value, host_task *to)
{
	volatile uint8_t locals[4096];
	const double kept = value * 1.5 + depth;
	double below;

	locals[0] = locals[4095] = (uint8_t)depth;
	if (depth)
		below = nest(depth - 1, value + 1.0, to);
	else
	{
		host_task_switch(to);
		below = 0.0;
	}
	if (locals[0] != (uint8_t)depth || locals[4095] != (uint8_t)depth || kept != value * 1.5 + depth)
		problems++;
	return below + kept;
}

static void run_rounds(int *rounds, double value, host_task *self, host_task **to)
{
	double expected = 0.0;

	for (int depth = 0; depth <= DEPTH; depth++)
		expected += (value + (DEPTH - depth)) * 1.5 + depth;
	for (;;)
	{
		if (host_task_current() != self)
			problems++;
		if (nest(DEPTH, value, *to) != expected)
			problems++;
		++*rounds;
	}
}

static void run_first(void)
{
	run_rounds(&first_rounds, 3.0, first, &second);
}

static void run_second(void)
{
	run_rounds(&second_rounds, 7.0, second, &main_task);
}

int main(void)
{
	main_task = host_task_main();
	first = host_task_create(run_first);
	second = host_task_create(run_second);
	for (int round = 0; round < ROUNDS; round++)
		host_task_switch(first);
	if (first_rounds != ROUNDS - 1 || second_rounds != ROUNDS - 1 || host_task_current() != main_task)
		problems++;
	printf("tasks: %d and %d rounds, %d problems\n", first_rounds, second_rounds, problems);
	return problems ? 1 : 0;
}
