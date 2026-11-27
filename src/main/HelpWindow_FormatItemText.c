#pragma opt_common_subs off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u16 h0; u8 pad2[2]; u8 f4; u8 pad5[0x12 - 5]; u8 f12;
    u8 pad13[0x24 - 0x13]; u8 fl : 1;
} R;
extern R *ItemData_GetRecord(u32);
extern u8 *Msg_GetString(u16, u32, u32);
extern void Text_Copy(u8 *, u8 *);
extern s32 ItemData_IsWeapon(u32);
extern void Text_Concat(u8 *, u8 *, u8 *);
extern void Text_ConcatenateControlTerminatedStrings(u8 *, u8 *, u8 *);
extern u32 Text_GetSizeWithTerminator(u8 *);
extern u32 Text_GetLineLength(u8 *);
extern u8 Text_MakeControlCode(u32);
extern u8 Text_MakeControlArgument(u32, u32);

#define TAIL(s, n) do { u8 *q; u8 c; (s)[n] = Text_MakeControlCode(0); c = Text_MakeControlArgument(0, 0); q = (s) + (n); q[1] = c; q[2] = 0; } while (0)

static inline BOOL rng1(u32 v)
{
    if (v != 0 && v < 0x19c) return 1;
    return 0;
}
static inline BOOL rng2(u32 v)
{
    if (v >= 0x19c && v < 0x1af) return 1;
    return 0;
}

void HelpWindow_FormatItemText(u8 *s, u32 id)
{
    R *rec = 0;
    u8 *t;
    s32 n;
    u32 len;
    if (rng1(id)) rec = ItemData_GetRecord(id);
    if (id == 0) {
        s[0] = 0;
    } else if (rec != 0) {
        Text_Copy(s, Msg_GetString(rec->h0 + 0x4662, 0, 0));
        if (ItemData_IsWeapon(id) != 0) {
            if (rec->fl == 1) {
                Text_Concat(s, s, Msg_GetString(0x4661, 0, 0));
            } else {
                Text_Concat(s, s, Msg_GetString(0x4660, 0, 0));
            }
        }
        if (rec->f4 != 0) {
            Text_Concat(s, s, Msg_GetString(0x465f, 0, 0));
            Text_Concat(s, s, Msg_GetString(rec->f4 + 0x46bc, 0, 0));
        }
        n = Text_GetSizeWithTerminator(s) - 1;
        TAIL(s, n);
        if (rec->f12 != 0) {
            Text_ConcatenateControlTerminatedStrings(s, s, Msg_GetString(rec->f12 + 0x46c4, 0, 0));
            n = Text_GetSizeWithTerminator(s) - 1;
            TAIL(s, n);
        }
    } else if (rng2(id)) {
        Text_Copy(s, Msg_GetString(0x4686, 0, 0));
        n = Text_GetSizeWithTerminator(s) - 1;
        TAIL(s, n);
    }
    t = Msg_GetString(id + 0x9858, 0, 0);
    len = Text_GetSizeWithTerminator(s);
    if (len + Text_GetLineLength(t) <= 0xc8) Text_ConcatenateControlTerminatedStrings(s, s, t);
}
