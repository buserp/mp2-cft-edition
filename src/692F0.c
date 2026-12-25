#include "common.h"
#include "game/unlock_all.h"

INCLUDE_ASM("asm/nonmatchings/692F0", func_800686F0_692F0);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068720_69320);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068744_69344);

INCLUDE_ASM("asm/nonmatchings/692F0", func_8006877C_6937C);

INCLUDE_ASM("asm/nonmatchings/692F0", func_800687B8_693B8);

#if UNLOCK_ALL
// Takes the place of func_800687FC_693FC, which nothing calls. Code and tables have to
// fit in its 0x168 bytes so that nothing after them moves.

#define IN_TEXT __attribute__((section(".text")))

void func_800461C8_46DC8(void);

extern u8 D_800F8C60[]; // save data
extern const u8 unlockMinigames[9];
extern const u8 unlockFlags[12];

// Called by func_8007DD68_7E968 in place of func_800461C8_46DC8, right after the save data
// is loaded or reset. Only adds unlocks, so records and coins are kept.
void UnlockAll(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        D_800F8C60[0x1C + i] |= unlockMinigames[i]; // found
        // the duel minigames (0x3A-0x3F) are only ever found, not bought
        D_800F8C60[0x25 + i] |= (i == 7) ? 1 : unlockMinigames[i];
    }
    for (i = 0; i < 12; i++) {
        _SetFlag(unlockFlags[i]);
    }
    func_800461C8_46DC8();
}

// One bit per minigame, lowest bit first. Leaves out the entries that have no minigame
// (0x09, 0x18, 0x1C, 0x21, 0x2E, 0x37) and 0x39, which the game never unlocks.
const u8 unlockMinigames[9] IN_TEXT = {
    0xFF, 0xFD, 0xFF, 0xEE, 0xFD, 0xBF, 0x7F, 0xFD, 0xFF,
};

const u8 unlockFlags[12] IN_TEXT = {
    0x01, 0x0A,                   // Bowser Land, and its takeover of the hub is over
    0x05, 0x06, 0x07, 0x08, 0x09, // the other boards have been played
    0x0B, 0x14,                   // credits seen, and the message about it
    0x0F, 0x10, 0x11,             // Mini-Game Coaster cleared on Easy, Normal and Hard
};

__asm__(".section .text\n.org UnlockAll + 0x168");
#else
INCLUDE_ASM("asm/nonmatchings/692F0", func_800687FC_693FC);
#endif

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068964_69564);

INCLUDE_ASM("asm/nonmatchings/692F0", func_800689A0_695A0);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068A20_69620);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068A84_69684);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068AE0_696E0);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068B80_69780);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068C14_69814);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068C48_69848);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068CD4_698D4);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068D24_69924);
