#include "types.h"

typedef struct {
    u8 t[4];
    s8 v;
} L;

extern s32 SaveMenu_ReadBackupBlocking(void *o, void *h, void *buf, s32 five, s32 c);
extern s32 SaveMenu_WriteBackupBlocking(void *o, void *h, void *buf, s32 five, s32 c);
extern s32 strcmp(void *a, void *b);
extern s32 Language_InitializeResourceIndexFromOwnerInfo(void);
extern void Language_SetResourceIndex(s32 v);
extern u8 gSaveMenuLanguageRecordSignatureStorage[];

s32 SaveMenu_LoadOrInitializeLanguageRecord(void *h, s32 n)
{
    L l;
    s32 v;
    s32 r;
    r = SaveMenu_ReadBackupBlocking(0, h, l.t, 5, n - 5);
    if (r == 0) {
        v = l.v;
        l.v = 0;
        if (strcmp(gSaveMenuLanguageRecordSignatureStorage, l.t) == 0 && v >= 0 && v <= 3 && v != 1) {
            Language_SetResourceIndex(v);
        } else {
            l.v = Language_InitializeResourceIndexFromOwnerInfo();
            l.t[0] = 0x4c;
            l.t[1] = 0x41;
            l.t[2] = 0x4e;
            l.t[3] = 0x47;
            r = SaveMenu_WriteBackupBlocking(0, h, l.t, 5, n - 5);
        }
    }
    return r;
}
