#ifndef __MINIGAME_POOL_H
#define __MINIGAME_POOL_H

// Which minigames the end-of-turn (and battle) roulette may pick.
// 1 = can be picked, 0 = never picked. Build with `make COMPARE=0` after changing.
//
// The roulette re-rolls games already on the wheel or played recently, so it hangs
// if a pool is too small. The history shrinks as games are excluded to avoid this.
//
// (late) = only in the last 15 turns, (locked) = needs its flag set in the save data
// Neither counts towards the minimums below.

// 4-player: keep at least 6 that are not (late) or (locked)
#define MG_LAVA_TILE_ISLE          1
#define MG_HOT_ROPE_JUMP           1
#define MG_SHELL_SHOCKED           1
#define MG_TOAD_IN_THE_BOX         1
#define MG_MECHA_MARATHON          1
#define MG_ROLL_CALL               1
#define MG_ABANDON_SHIP            1
#define MG_PLATFORM_PERIL          1
#define MG_TOTEM_POLE_POUND        1
#define MG_BUMPER_BALLS            1
#define MG_BOMBS_AWAY              1
#define MG_TIPSY_TOURNEY           1
#define MG_HONEYCOMB_HAVOC         1
#define MG_HEXAGON_HEAT            1
#define MG_SKATEBOARD_SCAMPER      1
#define MG_SLOT_CAR_DERBY          1
#define MG_SHY_GUY_SAYS            1
#define MG_SNEAK_N_SNORE           1
#define MG_DIZZY_DANCING           1
#define MG_TILE_DRIVER             1
#define MG_DEEP_SEA_SALVAGE        1 // (late)

// 1-vs-3: keep at least 4 that are not (late) or (locked)
#define MG_BOWL_OVER               1
#define MG_RAINBOW_RUN             1 // (locked)
#define MG_CRANE_GAME              1
#define MG_MOVE_TO_THE_MUSIC       1
#define MG_BOB_OMB_BARRAGE         1
#define MG_LOOK_AWAY               1
#define MG_SHOCK_DROP_OR_ROLL      1
#define MG_LIGHTS_OUT              1
#define MG_FILET_RELAY             1
#define MG_ARCHERIVAL              1
#define MG_QUICKSAND_CACHE         1 // (late)

// 2-vs-2: keep at least 4 that are not (late) or (locked)
#define MG_TOAD_BANDSTAND          1
#define MG_BOBSLED_RUN             1
#define MG_HANDCAR_HAVOC           1
#define MG_BALLOON_BURST           1
#define MG_SKY_PILOTS              1
#define MG_SPEED_HOCKEY            1
#define MG_CAKE_FACTORY            1
#define MG_DUNGEON_DASH            1 // (locked)
#define MG_MAGNET_CARTA            1 // (late)
#define MG_LOONEY_LUMBERJACKS      1
#define MG_TORPEDO_TARGETS         1
#define MG_DESTRUCTION_DUET        1

// Battle: keep at least 4 that are not (late) or (locked)
#define MG_GRAB_BAG                1
#define MG_BUMPER_BALLOON_CARS     1
#define MG_RAKIN_EM_IN             1
#define MG_DAY_AT_THE_RACES        1
#define MG_FACE_LIFT               1
#define MG_CRAZY_CUTTERS           1
#define MG_HOT_BOB_OMB             1
#define MG_BOWSERS_BIG_BLAST       1

// Derived values, no need to edit below

// Roulette slots shown per category
#define MG_SLOTS_4P 5
#define MG_SLOTS_OTHER 3

// Recently played games to avoid: the original value, or fewer for small pools
#define MG_HISTORY(always, slots) \
    ((always) - (slots) < (slots) ? (always) - (slots) : (slots))

#define MG_ALWAYS_4P \
    (MG_LAVA_TILE_ISLE + MG_HOT_ROPE_JUMP + MG_SHELL_SHOCKED + \
     MG_TOAD_IN_THE_BOX + MG_MECHA_MARATHON + MG_ROLL_CALL + \
     MG_ABANDON_SHIP + MG_PLATFORM_PERIL + MG_TOTEM_POLE_POUND + \
     MG_BUMPER_BALLS + MG_BOMBS_AWAY + MG_TIPSY_TOURNEY + \
     MG_HONEYCOMB_HAVOC + MG_HEXAGON_HEAT + MG_SKATEBOARD_SCAMPER + \
     MG_SLOT_CAR_DERBY + MG_SHY_GUY_SAYS + MG_SNEAK_N_SNORE + \
     MG_DIZZY_DANCING + MG_TILE_DRIVER)
#define MG_COUNT_4P (MG_ALWAYS_4P + MG_DEEP_SEA_SALVAGE)
#if MG_ALWAYS_4P < 6
#error "Too many 4-player minigames excluded: keep at least 6 that are not (late) or (locked)"
#endif

#define MG_ALWAYS_1V3 \
    (MG_BOWL_OVER + MG_CRANE_GAME + MG_MOVE_TO_THE_MUSIC + \
     MG_BOB_OMB_BARRAGE + MG_LOOK_AWAY + MG_SHOCK_DROP_OR_ROLL + \
     MG_LIGHTS_OUT + MG_FILET_RELAY + MG_ARCHERIVAL)
#define MG_COUNT_1V3 (MG_ALWAYS_1V3 + MG_RAINBOW_RUN + MG_QUICKSAND_CACHE)
#if MG_ALWAYS_1V3 < 4
#error "Too many 1-vs-3 minigames excluded: keep at least 4 that are not (late) or (locked)"
#endif

#define MG_ALWAYS_2V2 \
    (MG_TOAD_BANDSTAND + MG_BOBSLED_RUN + MG_HANDCAR_HAVOC + \
     MG_BALLOON_BURST + MG_SKY_PILOTS + MG_SPEED_HOCKEY + \
     MG_CAKE_FACTORY + MG_LOONEY_LUMBERJACKS + MG_TORPEDO_TARGETS + \
     MG_DESTRUCTION_DUET)
#define MG_COUNT_2V2 (MG_ALWAYS_2V2 + MG_DUNGEON_DASH + MG_MAGNET_CARTA)
#if MG_ALWAYS_2V2 < 4
#error "Too many 2-vs-2 minigames excluded: keep at least 4 that are not (late) or (locked)"
#endif

#define MG_ALWAYS_BATTLE \
    (MG_GRAB_BAG + MG_BUMPER_BALLOON_CARS + MG_RAKIN_EM_IN + \
     MG_DAY_AT_THE_RACES + MG_FACE_LIFT + MG_CRAZY_CUTTERS + \
     MG_HOT_BOB_OMB + MG_BOWSERS_BIG_BLAST)
#define MG_COUNT_BATTLE (MG_ALWAYS_BATTLE)
#if MG_ALWAYS_BATTLE < 4
#error "Too many Battle minigames excluded: keep at least 4 that are not (late) or (locked)"
#endif

#endif
