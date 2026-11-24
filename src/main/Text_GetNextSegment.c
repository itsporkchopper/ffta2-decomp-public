#include "types.h"


extern s32 Text_IsControlCode(u8 c);
extern s32 Text_ControlCodeEquals(u32 c, s32 m);

static inline s32 t1(u32 c) { return Text_ControlCodeEquals(c, 1); }
static inline s32 t0(u32 c) { return Text_ControlCodeEquals(c, 0); }

u8 *Text_GetNextSegment(u8 *s)
{
    s32 i = 0;
    s32 j;
    u8 c;
    goto cond;
body:
    if (Text_IsControlCode(c) != 0) {
        if (t1(s[i]) != 0) {
            return 0;
        }
        if (t0(s[i]) != 0) {
            j = i + 2;
            if (t1(s[j]) == 0) {
                if (s[j] != 0) {
                    return s + j;
                }
            }
        }
        i++;
    }
    i++;
cond:
    if ((c = s[i]) != 0) goto body;
    return 0;
}
