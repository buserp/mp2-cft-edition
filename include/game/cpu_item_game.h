#ifndef __CPU_ITEM_GAME_H
#define __CPU_ITEM_GAME_H

// 1 = CPU players get their item right away instead of playing the item minigame
// 0 = original behavior
#define SKIP_CPU_ITEM_GAMES 0

s32 RollCpuItem(s32 playerIndex);
void SkipCpuItemGame(void);

#endif
