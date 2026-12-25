#ifndef __UNLOCK_ALL_H
#define __UNLOCK_ALL_H

// 1 = everything is unlocked in every save file, new or existing
// 0 = original behavior
//
// The unlocks become a permanent part of the save file the next time the game saves.
#define UNLOCK_ALL 1

void UnlockAll(void);

#endif
