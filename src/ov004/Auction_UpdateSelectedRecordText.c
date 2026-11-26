#include "types.h"
#pragma opt_lifetimes off

extern s8 data_021318a6;
extern int func_020e88e8(int);
extern void func_020e89b4(int);
extern int func_020e8a70(void);
extern void func_020e89a0(void);
extern u8 *UiElement_FindById(u8 *, int);
extern void UiText_SetMessage(u8 *, u32, int);
extern void Msg_GetString(u32, u32 *, int);
extern void UiText_SetString(u8 *, u32, int);
extern u32 Text_GetNextSegment(u32);

void Auction_UpdateSelectedRecordText(u8 *obj)
{
    u32 v;
    u32 r;
    u8 *h;
    u8 *h2;
    r = func_020e88e8(data_021318a6);
    if (r == 0x20 || (func_020e89b4(data_021318a6), func_020e8a70() != 0)) {
        r = 0x32e8;
    } else {
        r = r + 0x32c8;
    }
    UiText_SetMessage(UiElement_FindById(obj + 0x24, 1), (u16)r, 0);
    func_020e89a0();
    r = func_020e88e8(data_021318a6) + 0xd2f0;
    func_020e89b4(data_021318a6);
    if (func_020e8a70() != 0) r = 0xd310;
    Msg_GetString((u16)r, &v, 0);
    UiText_SetString(UiElement_FindById(obj + 0x24, 4), v, 0);
    r = (u32)UiElement_FindById(obj + 0x24, 5);
    if (v != 0) v = Text_GetNextSegment(v);
    UiText_SetString((u8 *)r, v, 0);
    r = (u32)UiElement_FindById(obj + 0x24, 6);
    if (v != 0) v = Text_GetNextSegment(v);
    UiText_SetString((u8 *)r, v, 0);
}
