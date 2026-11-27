#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x6e];
    u8 b6e;
    u8 b6f;
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x6c - 0xc];
    P *p6c;
    u8 pad70[0x608 - 0x70];
    s8 cnt;
} Self;

extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_SetEntrySpriteAlpha(P *, s32);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(P *);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetTilePosition(s32, s32);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_RepackUnitGridEntries(Self *);
extern void MapCursor_GetTilePosition(s16 *, s32, s16 *);

static inline s32 hit(s32 x, s32 y, s32 l, s32 tp, s32 r, s32 bt)
{
    if (x < l || x > r) return 0;
    if (y < tp || y > bt) return 0;
    return 1;
}
s32 PartyMenu_ProcessUnitGridReorderInput(Self *self) {
    P *r4 = self->p6c;
    u32 r5 = Pad_GetPressed();
    u32 f = Touch_GetFlags();
    P *q;
    s32 i;
    s32 k;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s16 s8;
    s16 s6;
    s16 s4;
    s16 s2;
    u8 b[2];
    if (r4 == 0) {
        return 2;
    }
    if (f & 2) {
        if (Touch_GetPos(&b[1], &b[0]) != 0) {
            if (UiTextPanel_GetTouchStateById(0x26) == 3) {
                r5 = 2;
            } else if (HitRects_HasOtherHitAt(0, b[1], b[0]) == 0) {
                MapCursor_GetScreenPosition(&s4, &s2);
                left = s4 - 0x10;
                top = s2 - 8;
                right = left + 0x20;
                bottom = top + 0x10;
                if (hit(b[1], b[0], left, top, right, bottom)) {
                    r5 = 1;
                }
            }
        }
    }
    if (r5 & 2) {
        Sound_PlayMenuEffect(4);
        PartyMenu_SetEntrySpriteAlpha(r4, 0x1f);
        i = 0;
        goto c1;
    b1:
        q = self->arr[i];
        q->b6e = i % 6;
        q->b6f = (i / 6) * 2 + 2;
        MenuUnitSprite_UpdateWorldPositionFromTile(q);
        i++;
    c1:
        if (i < self->cnt) goto b1;
        MapCursor_SetMode(4);
        MapCursor_SetTilePosition(self->p6c->b6e, self->p6c->b6f);
        return 2;
    } else if (r5 & 1) {
        PartyMenu_SetEntrySpriteAlpha(r4, 0x1f);
        Sound_PlayMenuHenseiEffect(3);
        PartyMenu_RepackUnitGridEntries(self);
        return 1;
    } else {
        P *q;
        MapCursor_GetTilePosition(&s8, 0, &s6);
        r4->b6e = s8;
        r4->b6f = s6;
        MenuUnitSprite_UpdateWorldPositionFromTile(r4);
        PartyMenu_SetEntrySpriteAlpha(r4, 0x10);
        k = 0;
        i = k;
        goto c2;
    b2:
        q = self->arr[i];
        if (q == r4) {
            i++;
            goto c2;
        }
        {
            u8 row = k % 6;
            u8 col = (k / 6) * 2 + 2;
            k++;
            if (s8 == row && s6 == col) goto c2;
            q->b6e = row;
            q->b6f = col;
        }
        MenuUnitSprite_UpdateWorldPositionFromTile(q);
        i++;
    c2:
        if (i < self->cnt) goto b2;
        return 0;
    }
}
