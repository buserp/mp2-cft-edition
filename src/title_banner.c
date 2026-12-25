#include "common.h"
#include "game/title_banner.h"

// Sits in the unused space at the end of the ROM. The size is fixed so that the ROM
// layout stays the same, which leaves room for images of up to 8179 pixels.

#if SHOW_TITLE_BANNER
u8 titleBanner[0x8000] = {
#include "title_banner.inc.c"
};
#else
__asm__(".section .data\n.fill 0x8000, 1, 0xFF\n.section .text");
#endif
