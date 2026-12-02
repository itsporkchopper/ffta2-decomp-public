#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 v[1];
    u8 pad1[0x19c - 6];
    u8 f19c;
    u8 f19d;
} P;
typedef struct { u32 a; P *p; } G;
typedef struct {
    u8 pad[0x84];
    u8 f : 1;
    u8 pad2[3];
    u32 firstSegmentElement;
    u32 secondSegmentElement;
    u32 thirdSegmentElement;
} O;
extern G gShop;
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
extern void UiText_SetString(u32 textElement, u32 text, u32 textAux);
extern u32 Text_GetNextSegment(u32 encodedText);

void Shop_UpdateSellItemHelpText(O *o)
{
    u32 textSegment;
    P *p;
    u16 *q;
    u32 fl;
    u32 x;
    if (!o->f) {
        return;
    }
    o->f = 0;
    p = gShop.p;
    q = &p->v[p->f19d];
    fl = p->f19c;
    x = *q;
    if (fl != 0) {
        textSegment = Msg_GetString((u16)(x + 0x9858), 0, 0);
    } else {
        textSegment = Msg_GetString(0x9858, 0, 0);
    }
    UiText_SetString(o->firstSegmentElement, textSegment, 0);
    if (textSegment != 0) {
        textSegment = Text_GetNextSegment(textSegment);
    }
    UiText_SetString(o->secondSegmentElement, textSegment, 0);
    if (textSegment != 0) {
        textSegment = Text_GetNextSegment(textSegment);
    }
    UiText_SetString(o->thirdSegmentElement, textSegment, 0);
}
