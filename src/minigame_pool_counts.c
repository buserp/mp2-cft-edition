#include "common.h"
#include "game/minigame_pool.h"

// GCC pads .data to 16 bytes, so this file has to cover the whole 16-byte block.
// These two variables are unrelated to minigames. They are
// the end of the table at D_800CBD77_CC977 and a zero word.
u8 D_800CBDC0_CC9C0[4] = { 7, 7, 7, 0 };
s32 D_800CBDC4_CC9C4 = 0;

// Entries in each minigame_pool.c list: 4P, 1v3, 2v2, unused, battle, unused
u8 D_800CBDC8_CC9C8[8] = {
    MG_COUNT_4P, MG_COUNT_1V3, MG_COUNT_2V2, 1, MG_COUNT_BATTLE, 1
};
