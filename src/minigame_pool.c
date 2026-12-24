#include "common.h"
#include "game/minigame_pool.h"

// Minigame IDs the roulette (func_8004AD34_4B934) draws from, by category.
// Array sizes are fixed so that nothing after them moves.

u8 D_800CBCD0_CC8D0[24] = { // 4-player
#if MG_LAVA_TILE_ISLE
    0x25,
#endif
#if MG_HOT_ROPE_JUMP
    0x26,
#endif
#if MG_SHELL_SHOCKED
    0x27,
#endif
#if MG_TOAD_IN_THE_BOX
    0x28,
#endif
#if MG_MECHA_MARATHON
    0x29,
#endif
#if MG_ROLL_CALL
    0x2A,
#endif
#if MG_ABANDON_SHIP
    0x2B,
#endif
#if MG_PLATFORM_PERIL
    0x2C,
#endif
#if MG_TOTEM_POLE_POUND
    0x2D,
#endif
#if MG_BUMPER_BALLS
    0x2E,
#endif
#if MG_BOMBS_AWAY
    0x30,
#endif
#if MG_TIPSY_TOURNEY
    0x31,
#endif
#if MG_HONEYCOMB_HAVOC
    0x32,
#endif
#if MG_HEXAGON_HEAT
    0x33,
#endif
#if MG_SKATEBOARD_SCAMPER
    0x34,
#endif
#if MG_SLOT_CAR_DERBY
    0x35,
#endif
#if MG_SHY_GUY_SAYS
    0x36,
#endif
#if MG_SNEAK_N_SNORE
    0x37,
#endif
#if MG_DIZZY_DANCING
    0x45,
#endif
#if MG_TILE_DRIVER
    0x46,
#endif
#if MG_DEEP_SEA_SALVAGE
    0x48,
#endif
};

u8 D_800CBCE8_CC8E8[12] = { // 1-vs-3
#if MG_BOWL_OVER
    0x0F,
#endif
#if MG_RAINBOW_RUN
    0x10,
#endif
#if MG_CRANE_GAME
    0x11,
#endif
#if MG_MOVE_TO_THE_MUSIC
    0x12,
#endif
#if MG_BOB_OMB_BARRAGE
    0x13,
#endif
#if MG_LOOK_AWAY
    0x14,
#endif
#if MG_SHOCK_DROP_OR_ROLL
    0x15,
#endif
#if MG_LIGHTS_OUT
    0x16,
#endif
#if MG_FILET_RELAY
    0x17,
#endif
#if MG_ARCHERIVAL
    0x18,
#endif
#if MG_QUICKSAND_CACHE
    0x47,
#endif
};

u8 D_800CBCF4_CC8F4[12] = { // 2-vs-2
#if MG_TOAD_BANDSTAND
    0x1A,
#endif
#if MG_BOBSLED_RUN
    0x1B,
#endif
#if MG_HANDCAR_HAVOC
    0x1C,
#endif
#if MG_BALLOON_BURST
    0x1E,
#endif
#if MG_SKY_PILOTS
    0x1F,
#endif
#if MG_SPEED_HOCKEY
    0x20,
#endif
#if MG_CAKE_FACTORY
    0x21,
#endif
#if MG_DUNGEON_DASH
    0x23,
#endif
#if MG_MAGNET_CARTA
    0x24,
#endif
#if MG_LOONEY_LUMBERJACKS
    0x42,
#endif
#if MG_TORPEDO_TARGETS
    0x43,
#endif
#if MG_DESTRUCTION_DUET
    0x44,
#endif
};

u8 D_800CBD00_CC900[8] = { // Battle
#if MG_GRAB_BAG
    0x07,
#endif
#if MG_BUMPER_BALLOON_CARS
    0x08,
#endif
#if MG_RAKIN_EM_IN
    0x09,
#endif
#if MG_DAY_AT_THE_RACES
    0x0B,
#endif
#if MG_FACE_LIFT
    0x0C,
#endif
#if MG_CRAZY_CUTTERS
    0x0D,
#endif
#if MG_HOT_BOB_OMB
    0x0E,
#endif
#if MG_BOWSERS_BIG_BLAST
    0x41,
#endif
};

// Unused categories 3 and 5
u8 D_800CBD08_CC908[4] = { 0 };
u8 D_800CBD0C_CC90C[4] = { 0 };

// Roulette slots per category: 4P, 1v3, 2v2, unused, battle, unused
u8 D_800CBD10_CC910[8] = {
    MG_SLOTS_4P, MG_SLOTS_OTHER, MG_SLOTS_OTHER, 5, MG_SLOTS_OTHER, 3
};

// Recently played games remembered per category (must be 1 to 5)
u8 D_800CBD18_CC918[8] = {
    MG_HISTORY(MG_ALWAYS_4P, MG_SLOTS_4P),
    MG_HISTORY(MG_ALWAYS_1V3, MG_SLOTS_OTHER),
    MG_HISTORY(MG_ALWAYS_2V2, MG_SLOTS_OTHER),
    5,
    MG_HISTORY(MG_ALWAYS_BATTLE, MG_SLOTS_OTHER),
    3
};
