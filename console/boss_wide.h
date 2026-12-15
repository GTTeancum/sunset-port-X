#ifndef SSRIDERS_BOSS_WIDE_H
#define SSRIDERS_BOSS_WIDE_H
#include <stdint.h>

enum { BOSS_WIDE_WORDS = 228 };
/* Numeric wire fields; never serialize compiler-sized int, bool or pointers. */
void boss_wide_checkpoint_save(uint32_t words[BOSS_WIDE_WORDS]);
void boss_wide_checkpoint_load(const uint32_t words[BOSS_WIDE_WORDS]);
#endif
