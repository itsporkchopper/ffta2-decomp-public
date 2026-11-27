#pragma opt_common_subs off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
typedef struct {
    u8 f0;
    u8 n;
    u16 f2;
    u16 ids[8];
    s32 flag : 1;
    u32 f1 : 1;
    u32 pad : 30;
    u8 st;
} S;
typedef struct { u8 a; u8 p[2]; u8 f3 : 1; } C2;
typedef struct { u32 w; u32 x; } W;
typedef struct { u8 b; u8 p[7]; } B;
extern const W gMenuWidgetFirstEntryStateFilterMask[5];
extern const B gMenuWidgetEntryStateFilterRecordTailStorage[];
extern F *MenuWidget_GetSavedEntryRecord(u32 id);
extern C2 *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_BuildEntryGroupSummaryFromSceneParameters(u32 id, S *o, u16 *src);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, S *o);
extern s32 MenuWidget_HasEntryResultCodeTwoOrThree(F *p);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(F *p);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(F *p);
extern s32 MenuWidget_IsEntryFlagSet(u32 id);

#define COUNT() (src != 0 ? MenuWidget_BuildEntryGroupSummaryFromSceneParameters(id, &buf, src) : MenuWidget_BuildEntryGroupSummaryFromRecords(id, &buf))

s32 MenuWidget_MatchesEntryFilter(u32 mask, s32 id, s32 flag, u16 *src)
{
    S buf;
    s32 i;
    F *q;
    C2 *c;
    s32 n;
    s32 k;
    u16 *ids;
    F *t;
    c = 0;
    q = MenuWidget_GetSavedEntryRecord(id);
    if (src == 0) c = SystemData_GetMenuEntryDefinition(id);
    if (flag == 0) {
        if (src != 0) {
            if (src[0] != 0 && id != src[0]) return 0;
        } else {
            if (c->a == 5) return 0;
        }
    }
    if (mask & 0x400) {
        if (q->lo == 5) return 1;
        n = COUNT();
        k = 0;
        ids = buf.ids;
        goto c1;
    b1:
        if (MenuWidget_GetSavedEntryRecord(ids[k])->lo == 0xa) return 1;
        k++;
    c1:
        if (k < n) goto b1;
    }
    if (mask & 0x4000) {
        if (q->lo == 8) return 1;
        n = COUNT();
        if (buf.flag == 0) {
            i = 0;
            ids = buf.ids;
            goto c2;
        b2:
            if (MenuWidget_GetSavedEntryRecord(ids[i])->lo == 8) return 1;
            i++;
        c2:
            if (i < n) goto b2;
        }
    }
    if (q->lo == 6) {
        if (mask & 0x800) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(q) != 0) return 1;
        }
        if (mask & 0x1000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(q) == 0) return 1;
        }
    }
    if (q->lo == 8) {
        if (mask & 0x8000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(q) != 0) return 1;
        }
        if (mask & 0x10000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(q) == 0) return 1;
        }
    }
    if (src != 0) {
        if (((u8 *)src)[0x21] & 2) return 0;
    } else {
        if (c->a == 3) {
            if (mask & 0x40000000) {
                if (c->f3 != 0) {
                    if (MenuWidget_IsEntryFlagSet(id) != 0) return 1;
                }
            }
            return 0;
        }
    }
    if (mask & 0x40000000) {
        if (MenuWidget_HasNonzeroEntryRecordResultCode(q) != 0) return 1;
    }
    if (mask & 0x10000000) {
        if (MenuWidget_HasNonzeroEntryRecordResultCode(q) != 0) return 1;
    }
    if (mask & 0x20000000) {
        if (MenuWidget_IsEntryFlagSet(id) != 0) return 1;
    }
    if (mask & 0x2100) {
        n = COUNT();
        k = i = 0;
        flag = (s32)buf.ids; /* flag is dead here: it holds the ids base */
        goto c3;
    b3:
        if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(((u16 *)flag)[k])) != 0) {
            i = 1;
            goto e3;
        }
        k++;
    c3:
        if (k < n) goto b3;
    e3:
        ids = buf.ids;
        k = 0;
        goto c4;
    b4:
        {
            t = MenuWidget_GetSavedEntryRecord(ids[k]);
            if (i == 0 && (mask & 0x100) != 0) {
                if (t->lo == 3) return 1;
            }
            if ((mask & 0x2000) != 0 && i != 0) return 1;
        }
        k++;
    c4:
        if (k < n) goto b4;
    }
    id = 0;
    goto c5;
b5:
    if (mask & gMenuWidgetFirstEntryStateFilterMask[id].w) {
        if (gMenuWidgetEntryStateFilterRecordTailStorage[id].b == q->lo) return 1;
    }
    id++;
c5:
    if (id < sizeof(gMenuWidgetFirstEntryStateFilterMask) / sizeof(gMenuWidgetFirstEntryStateFilterMask[0])) goto b5;
    if (mask & 0x40) {
        if (q->lo == 1 || q->lo == 2) {
            if (src != 0) {
                if (((u8 *)src)[0x21] & 4) return 1;
            } else {
                if (c->a == 4) return 1;
            }
        }
    }
    return 0;
}
