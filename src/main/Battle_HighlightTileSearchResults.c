#include "types.h"
typedef struct { u8 pad[0x10]; u8 w; u8 h; } S;
extern void func_02090640(void);
extern s32 func_020932d4(void *s, u8 x, u8 y, s32 b);
extern void Map_SetTileHighlightCode(u8 x, u8 y, s32 a);
extern void func_02090550();
void Battle_HighlightTileSearchResults(S *s, s32 a, s32 b)
{
    s16 x;
    s16 y;
    func_02090640();
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    if (func_020932d4(s, x, y, b) != 0) Map_SetTileHighlightCode(x, y, a);
    x++;
xcond:
    if (x < s->w) goto xbody;
    y++;
ycond:
    if (y < s->h) goto ybody;
    func_02090550(1);
}
