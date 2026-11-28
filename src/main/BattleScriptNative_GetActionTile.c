#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeGetActionTileArgumentFormat[];
extern void Unit_GetTilePosition(void *, u8 *, u8 *);
extern s32 Battle_BuildAbilityTileList(void *, void *, u16, u16, s32, u8, u8, s32, s32);
extern void *Mem_AllocHeap5(u32);
extern void Mem_Free(void *);
typedef struct { u8 pad[0x10]; s8 f10, f11; u8 pad2[10]; u32 f1c; u8 pad3[0xe]; u16 f2e; u8 pad4[6]; void *f38; } Q;
typedef struct { u8 pad[8]; Q *f8; } W;
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_GetActionTile(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    u8 u1, u0;
    u8 v1, v0;
    W *w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionTileArgumentFormat, &a, &b, &c);
    if (a < 0) {
        Q *q;
        Unit_GetTilePosition(w->f8->f38, &u1, &u0);
        q = w->f8;
        vmView->f208 = Battle_BuildAbilityTileList(0, q->f38, q->f2e, q->f1c, 1, u1, u0, q->f10, q->f11);
    } else {
        Q *q;
        s32 n;
        u8 *buf;
        vmView->f208 = 1;
        Unit_GetTilePosition(w->f8->f38, &v1, &v0);
        q = w->f8;
        n = Battle_BuildAbilityTileList(0, q->f38, q->f2e, q->f1c, 1, v1, v0, q->f10, q->f11);
        if (n == 0) {
            vmView->f208 = 0;
        } else {
            buf = Mem_AllocHeap5(n * 2);
            q = w->f8;
            n = Battle_BuildAbilityTileList(buf, q->f38, q->f2e, q->f1c, 1, v1, v0, q->f10, q->f11);
            if (a >= n) {
                vmView->f208 = 0;
            } else {
                *(s32 *)b = ((u8 (*)[2])buf)[a][0];
                *(s32 *)c = ((u8 (*)[2])buf)[a][1];
                vmView->f208 = 1;
            }
            Mem_Free(buf);
        }
    }
    return 2;
}
