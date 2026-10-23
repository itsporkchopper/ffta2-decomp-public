#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_0201eac8(void);
extern s32 func_0201ead8(void);
extern s32 func_0201eae8(void);
extern s32 func_0201eaf8(void);
s32 func_0203b968(S *s, u32 n)
{
    switch (n) {
    case 7: s->f208 = func_0201eac8(); return 2;
    case 8: s->f208 = func_0201ead8(); return 2;
    case 9: s->f208 = func_0201eae8(); return 2;
    case 10: s->f208 = func_0201eaf8(); return 2;
    default: return -1;
    }
}
