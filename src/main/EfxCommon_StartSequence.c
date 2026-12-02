#include "types.h"

typedef struct {
    s32 handle;
    s32 pad;
    s32 b;
    s32 pad2;
} EfxCommonHandleEntryView;

extern struct {
    EfxCommonHandleEntryView e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern u32 gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern u32 Efx_StartInstanceSequence(u32, s32);

u32 EfxCommon_StartSequence(s32 handle, s32 sequenceSelector)
{
    s32 i;
    u32 instance;
    u32 r;

    if (sequenceSelector <= 0) {
        return 0;
    }
    if (sequenceSelector >= 11) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (handle == gEfxCommonFirstHandleKey.e[i].handle) {
        instance = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        if (instance == 0) {
            return 0;
        }
        Mem_SetAllocMode(6);
        r = Efx_StartInstanceSequence(instance, sequenceSelector);
        Mem_ResetAllocMode();
        return r;
    }
    i++;
cond:
    if (i < 32) goto body;
    return 0;
}
