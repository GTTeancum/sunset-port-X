#ifndef SSRIDERS_BOSS_CHECKPOINT_H
#define SSRIDERS_BOSS_CHECKPOINT_H
#include <stdbool.h>
#include <stdint.h>

#if defined(SSRIDERS_BOSS_BANK) || defined(SSRIDERS_BOSS_CAPTURE)
void boss_checkpoint_assets_loaded(void);
void boss_checkpoint_begin(void);
bool boss_checkpoint_step(unsigned stage, unsigned seats, unsigned frames, bool crossing);
#endif
#ifdef SSRIDERS_BOSS_CAPTURE
void boss_checkpoint_capture_to(const char *path);
void boss_checkpoint_spawn(unsigned stage, unsigned seats, uint32_t table);
bool boss_checkpoint_write_capture(void);
#endif
#endif
