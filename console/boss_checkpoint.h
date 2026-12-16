#ifndef SSRIDERS_BOSS_CHECKPOINT_H
#define SSRIDERS_BOSS_CHECKPOINT_H
#include <stdbool.h>
#include <stdint.h>

#ifdef SSRIDERS_BOSS_CHECKPOINTS
void boss_checkpoint_open(const char *directory);
void boss_checkpoint_begin(void);
bool boss_checkpoint_step(unsigned stage, unsigned seats, unsigned crossing_frames, bool crossing);
void boss_checkpoint_spawn(unsigned stage, unsigned seats, uint32_t table);
void boss_checkpoint_flush(void);
#endif
#endif
