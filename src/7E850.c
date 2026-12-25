#include "common.h"
#include "game/unlock_all.h"

extern OSMesgQueue D_800FD3C8_FDFC8;
void HuPrcVSleep(void);

u16 func_8007DC50_7E850(void) {
    return GetSaveFileChecksum(0, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10);
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DC74_7E874);

extern u8 D_800EB900_EC500;

void func_8007DCAC_7E8AC(void) {
    u16 checksumResult;

    checksumResult = func_8007DC50_7E850();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8((EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10, &checksumResult, 2);
    }
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DCE8_7E8E8);

extern u8 D_800CCFBF_CDBBF;
extern s16 D_800CD590_CE190;
extern u8 D_800F8C60[]; // save data
extern u8 D_800FD420_FE020[];
extern u8 D_800FD8A8_FE4A8[];

s32 HuGetPadInserted(s16);
s32 func_8001AEDC_1BADC(void*);
s32 func_8001B078_1BC78(s32, void*, s16);
void func_8000EA88_F688(s32);
void func_800461C8_46DC8(void);
u16 func_8007DC74_7E874(void);
void func_8007DCE8_7E8E8(void);

// Loads the save data, or resets it if it isn't valid. Returns 1 if it was reset.
s32 func_8007DD68_7E968(void) {
    s32 sp10;
    s32 error;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        D_800CCFBF_CDBBF = 1;
    }

    error = 0;
    if (D_800CD590_CE190 == 0) {
        D_800CD590_CE190 = 1;
        error = func_8001AEDC_1BADC(&sp10);
        if (error != 0) {
            D_800EB900_EC500 = 0;
        } else {
            D_800EB900_EC500 = 1;
        }
    }

    if (D_800EB900_EC500 != 0) {
        error = func_8001B078_1BC78(0, D_800F8C60, 0xC4);
        for (i = 0; i < 4; i++) {
            error |= func_8001B078_1BC78((u16)(i * sizeof(GW_PLAYER) + 0xC4), &gPlayers[i], sizeof(GW_PLAYER));
        }
        error |= func_8001B078_1BC78(0x194, &GwSystem, sizeof(GW_SYSTEM));
        error |= func_8001B078_1BC78(0x1BC, D_800FD8A8_FE4A8, 0x12);
        error |= func_8001B078_1BC78(0x1CE, D_800FD420_FE020, 0x12);
    }

    GwSystem.chosenMinigameIndex = 0;
    if (error == 0) {
        if (func_8007DC74_7E874() != func_8007DC50_7E850()) {
            error = 1;
        }
    }
    if (D_800F8C60[0] != 5 || error != 0) {
        func_8007DCE8_7E8E8();
    }

#if UNLOCK_ALL
    UnlockAll();
#else
    func_800461C8_46DC8();
#endif
    if (_CheckFlag(2) != 0) {
        func_8000EA88_F688(0);
    } else {
        func_8000EA88_F688(1);
    }
    return (D_800F8C60[0] == 5) & (error != 0);
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DF5C_7EB5C);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DF98_7EB98);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E018_7EC18);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E070_7EC70);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E0C8_7ECC8);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E0F8_7ECF8);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E128_7ED28);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E150_7ED50);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E180_7ED80);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E224_7EE24);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E260_7EE60);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E2A0_7EEA0);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E4D4_7F0D4);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E560_7F160);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E5DC_7F1DC);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E638_7F238);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E754_7F354);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E8D4_7F4D4);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EA50_7F650);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EAF4_7F6F4);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EB2C_7F72C);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EB8C_7F78C);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EBFC_7F7FC);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007EC68_7F868);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007ECD0_7F8D0);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007ED44_7F944);

s32 func_8007EE0C_7FA0C(unkfunc_8007EE0C* arg0, void* GetEepType, char* arg2, s32 arg3) {
    OSMesgQueue sp10;
    OSMesg sp28;

    arg0->GetEepTypeFunc = GetEepType;
    arg0->unk4 = (void*)arg2;
    arg0->mesgQueue = &sp10;
    osCreateMesgQueue(&sp10, &sp28, 1);
    osSendMesg(&D_800FD3C8_FDFC8, arg0, 1);
    switch (arg3) {
    case 0:
        arg0->unk8 = 0;
        break;
    case 1:
        osRecvMesg(&sp10, 0, 1);
        break;
    case 2:
        while (osRecvMesg(&sp10, 0, 0) != 0) {
            HuPrcVSleep(); //sleep 1 frame
        }
        break;
    }
    return arg0->unk8;
}
