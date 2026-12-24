#include "common.h"
#include "game/cpu_item_game.h"

INCLUDE_ASM("asm/nonmatchings/69950", func_80068D50_69950);

INCLUDE_ASM("asm/nonmatchings/69950", func_80068DAC_699AC);

INCLUDE_ASM("asm/nonmatchings/69950", func_80068E64_69A64);

INCLUDE_ASM("asm/nonmatchings/69950", func_800691FC_69DFC);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069538_6A138);

INCLUDE_ASM("asm/nonmatchings/69950", func_800695AC_6A1AC);

INCLUDE_ASM("asm/nonmatchings/69950", func_800695D8_6A1D8);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006961C_6A21C);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069654_6A254);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069698_6A298);

INCLUDE_ASM("asm/nonmatchings/69950", func_800696E4_6A2E4);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069764_6A364);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069770_6A370);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006985C_6A45C);

INCLUDE_ASM("asm/nonmatchings/69950", func_800698F0_6A4F0);

INCLUDE_ASM("asm/nonmatchings/69950", func_80069C20_6A820);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006A018_6AC18);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006A608_6B208);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006A67C_6B27C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006AA90_6B690);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006ADC4_6B9C4);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006AE14_6BA14);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006AE38_6BA38);

#if SKIP_CPU_ITEM_GAMES
// Takes the place of func_8006AE5C_6BA5C. Code and tables have to
// fit in its 0x360 bytes so that nothing after them moves.

#define IN_TEXT __attribute__((section(".text")))

s32 func_8004E94C_4F54C(void);
s32 func_80059FD0_5ABD0(s32);

extern const u8 cpuItemFailOdds[2][4];
extern const u8 cpuItemPhaseTurns[3][2];
extern const u8 cpuItemLineupByRank[4][3];
extern const u8 cpuItemLineups[4][5];
extern const u8 cpuItemWeights[4][5][6];

// Picks what a CPU player would win from the item minigame, -1 for nothing.
s32 RollCpuItem(s32 playerIndex) {
    GW_PLAYER* player = &gPlayers[playerIndex];
    s32 length = GwSystem.current_game_length;
    s32 phase;
    s32 lineup;
    s32 slot;
    s32 roll;
    s32 item;

    if (rand8() % 100 < cpuItemFailOdds[GwSystem.current_board_index == 5][player->cpu_difficulty]) {
        return -1;
    }

    if (length > 2) {
        length = 0;
    }
    for (phase = 0; phase < 2; phase++) {
        if (GwSystem.current_turn <= cpuItemPhaseTurns[length][phase]) {
            break;
        }
    }

    lineup = cpuItemLineupByRank[func_80059FD0_5ABD0(playerIndex)][phase];
    if (lineup == 4) {
        lineup = (rand8() % 10 < 6) ? 0 : 1;
    }

    roll = rand8() % 100;
    for (slot = 0; slot < 4; slot++) {
        roll -= cpuItemWeights[lineup][slot][player->character];
        if (roll < 0) {
            break;
        }
    }

    item = cpuItemLineups[lineup][slot];
    // only one of item 3 can be in play
    if (item == 3 && func_8004E94C_4F54C() == 1) {
        item = (lineup == 1) ? 0 : 8;
    }
    return item;
}

// The tables below are copies from overlays 0x5F and 0x01-0x06, which aren't loaded here.

// % chance to win nothing, by CPU difficulty
const u8 cpuItemFailOdds[2][4] IN_TEXT = {
    { 30, 20, 10, 5 },
    { 50, 30, 10, 5 }, // Bowser Slots
};

// last turn of the early and middle phase, by game length
const u8 cpuItemPhaseTurns[3][2] IN_TEXT = {
    { 5, 15 },
    { 10, 20 },
    { 15, 35 },
};

// item line-up by rank and phase, 4 = randomly 0 or 1
const u8 cpuItemLineupByRank[4][3] IN_TEXT = {
    { 3, 3, 2 },
    { 3, 2, 2 },
    { 2, 4, 4 },
    { 2, 1, 0 },
};

const u8 cpuItemLineups[4][5] IN_TEXT = {
    { 4, 6, 7, 8, 9 },
    { 2, 3, 4, 5, 7 },
    { 0, 1, 2, 3, 6 },
    { 0, 1, 2, 5, 6 },
};

// % chance of each item in the line-up, by character
const u8 cpuItemWeights[4][5][6] IN_TEXT = {
    {
        { 5, 5, 5, 0, 20, 0 },
        { 35, 20, 0, 20, 0, 0 },
        { 0, 10, 35, 20, 0, 5 },
        { 0, 5, 0, 0, 20, 35 },
        { 60, 60, 60, 60, 60, 60 },
    },
    {
        { 80, 20, 0, 5, 0, 0 },
        { 5, 20, 10, 5, 10, 80 },
        { 5, 20, 0, 10, 80, 5 },
        { 0, 20, 10, 80, 0, 10 },
        { 10, 20, 80, 0, 10, 5 },
    },
    {
        { 10, 0, 10, 10, 10, 0 },
        { 5, 80, 5, 10, 0, 0 },
        { 0, 0, 80, 10, 30, 10 },
        { 5, 5, 5, 10, 30, 80 },
        { 80, 15, 0, 60, 30, 10 },
    },
    {
        { 10, 5, 5, 5, 0, 20 },
        { 5, 80, 5, 5, 10, 20 },
        { 0, 0, 80, 0, 40, 20 },
        { 5, 0, 0, 80, 30, 20 },
        { 80, 15, 10, 10, 20, 20 },
    },
};

__asm__(".section .text\n.org RollCpuItem + 0x360");
#else
INCLUDE_ASM("asm/nonmatchings/69950", func_8006AE5C_6BA5C);
#endif

INCLUDE_ASM("asm/nonmatchings/69950", func_8006B1BC_6BDBC);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006B4C4_6C0C4);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006B858_6C458);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006BD2C_6C92C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006BEE8_6CAE8);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006C3F4_6CFF4);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006CB20_6D720);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006CDF0_6D9F0);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006CF9C_6DB9C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D4D0_6E0D0);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D518_6E118);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D55C_6E15C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D580_6E180);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DA60_6E660);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DA84_6E684);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DAA8_6E6A8);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006E1C0_6EDC0);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006E45C_6F05C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006E71C_6F31C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006EB78_6F778);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006F10C_6FD0C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006F924_70524);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006FCE4_708E4);

INCLUDE_ASM("asm/nonmatchings/69950", func_800708AC_714AC);

INCLUDE_ASM("asm/nonmatchings/69950", func_80071928_72528);

INCLUDE_ASM("asm/nonmatchings/69950", func_80071FDC_72BDC);

INCLUDE_ASM("asm/nonmatchings/69950", func_8007273C_7333C);
