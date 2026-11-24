#include "types.h"
extern u8 *gWorldMap;
extern s8 data_0213143e;
extern s8 data_0213143d;
extern s8 data_ov003_0213ee2c[];
extern u32 SaveData_GetByteVariable();
extern void func_020cad14();
extern u32 SaveData_GetFlag();
extern void func_020cac64();
extern void SaveData_SetFlag();
extern u32 func_020918b4();
extern void func_ov003_0213e6a0();
extern void func_0201dd60();
extern void func_ov003_0213e294();
extern void func_ov003_0213ddb0();
extern void WorldMap_ClampScrollOffset();
extern void WorldMap_ReleaseListedEffects();
extern void func_ov003_021376d8();
extern void func_ov003_0213861c();
extern void func_020cab04();
extern void func_ov003_0213e018();
extern u32 Pad_GetPressed();
extern u32 Pad_GetHeld();
extern u32 Pad_GetRepeat();
extern u32 Touch_GetFlags();
extern u32 Touch_GetPos();
extern u32 func_ov003_02136568();
extern void func_020ca4ac();
extern u32 func_ov003_0213e764();
extern void func_ov003_0213ddf4();
extern void func_ov003_0213ca2c();
extern void func_ov003_02133824();
extern u32 func_020cad30();
extern void WorldMap_PlaySound();
extern u32 func_ov003_0213cd84();
extern u32 func_ov003_0213b858();
extern void func_ov003_02139cd8();
extern void func_ov003_0213b58c();
extern void func_ov003_0213d528();

typedef struct {
    u8 pad0[0xd8];
    u32 d8;
    u8 pad1[0x100 - 0xdc];
    s16 cur;
    u8 pad2[0x1bc - 0x102];
    u8 *p1bc;
} St;

typedef struct {
    u32 pad[3];
    void (*cb)(u32);
} Obj;

#define ST ((St *)gWorldMap)

void WorldMap_Main(Obj *obj)
{
    u32 r5, r6;
    u32 r7;
    s32 r8;
    u32 r9, r0;
    s32 sp4;
    u8 buf[2];

    SaveData_GetByteVariable(0x16);
    func_020cad14();
    if (SaveData_GetFlag(0x7c2)) {
        func_020cac64(1);
        SaveData_SetFlag(0x7c2, 0);
    }
    if (func_020918b4()) {
        func_ov003_0213e6a0();
        func_0201dd60(obj, func_ov003_0213e294);
    }
    r7 = SaveData_GetByteVariable(0x14);
    if (r7 == 0 && data_0213143e == 0 && data_0213143d == 0) {
        func_ov003_0213ddb0();
        WorldMap_ClampScrollOffset();
        WorldMap_ReleaseListedEffects();
        func_ov003_021376d8();
        func_ov003_0213861c();
        func_020cab04(obj, 0);
    }
    sp4 = 0;
    r8 = -1;
top:
    func_ov003_0213e018();
    {
        *(u32 *)(gWorldMap + 0x8460) = 0;
        *(u32 *)(gWorldMap + 0x8464) = 0x1f;
        *(u32 *)(gWorldMap + 0x8468) = 0;
        goto cond;
    body:
        {
            r9 = Pad_GetPressed();
            r5 = Pad_GetHeld();
            r6 = Pad_GetRepeat();
            r0 = Touch_GetFlags();
            if (r0 != 0) {
                if (r0 & 4) {
                    if (Touch_GetPos(buf + 1, buf)) {
                        r8 = ST->cur;
                    }
                } else if (r0 & 2) {
                    if (func_ov003_02136568()) {
                        r9 = 0x400;
                    } else if (r8 == ST->cur) {
                        r9 = 1;
                        func_020ca4ac();
                    }
                } else if (r0 & 1) {
                    r5 = func_ov003_0213e764(r5);
                }
            }
            func_ov003_0213ddf4(r5, r6, r9);
            if (r8 != ST->cur) {
                r8 = -1;
            }
            func_ov003_0213ddb0();
            WorldMap_ClampScrollOffset();
            func_ov003_0213ca2c();
            func_ov003_0213861c();
            if ((r9 & 0x400) || data_0213143e > 0 || data_0213143d > 0) {
                func_ov003_02133824(obj);
            }
            if ((r9 & 1) && func_020cad30(ST->cur)) {
                u32 t = SaveData_GetByteVariable(0x16);
                s32 c = ST->cur;
                if (c == t) {
                    *(u32 *)(ST->p1bc + 0x50) = 0;
                    sp4 = 1;
                    WorldMap_PlaySound(0x8002);
                    goto done;
                } else if (func_ov003_0213cd84(ST->d8, data_ov003_0213ee2c[t], data_ov003_0213ee2c[c], 0, 0)) {
                    *(u32 *)(ST->p1bc + 0x50) = 0;
                    WorldMap_PlaySound(1);
                    if (func_ov003_0213b858(obj)) {
                        sp4 = 1;
                        WorldMap_PlaySound(0x8002);
                        goto done;
                    }
                    *(u32 *)(ST->p1bc + 0x50) = 1;
                }
            }
            func_ov003_02139cd8();
            func_ov003_0213b58c(obj);
            obj->cb(1);
        }
    cond:
        if (r7 == 0) goto body;
    done:
        func_ov003_0213d528(obj, sp4);
        r7 = 0;
        goto top;
    }
}
