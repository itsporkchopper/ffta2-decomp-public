#include "types.h"
#pragma opt_propagation off
typedef struct Obj Obj;
struct Obj {
    s32 pad0; Obj *next; s32 id; s32 type;
    s16 x; s16 y; u16 w; u8 h;
    u8 p1[0x1a4 - 0x17];
    s32 st; s32 scale;
    u8 p2[0x268 - 0x1ac]; s32 *f268; u32 pad270; u32 fl : 1;
    u8 p3[0x388 - 0x274]; s32 f388;
};
typedef struct { Obj *head; u16 n; } List;
typedef struct { u8 cnt; u8 pad[3]; List *list; Obj *cur; } G;
typedef struct { s16 x0, y0, x1, y1; } R;
extern G gObjManager;
extern R gObjBoundsRectangles[];
extern s32 Obj_UpdateMessageWindow(Obj *o);
extern s32 Obj_UpdateFramedWindow(Obj *o);
extern s32 Obj_UpdateListWindow(Obj *o);
extern void Obj_DestroyById(s32 *p);
void Obj_UpdateAllAndCollectBounds(void)
{
    Obj *next;
    Obj *o;
    s32 dx;
    s32 dy;
    s32 flag;
    dx = 0;
    dy = 0;
    o = gObjManager.list->head;
    goto cond;
body:
    next = o->next;
    flag = 0;
    switch (o->type) {
    case 0:
        dx = 12;
        dy = 6;
        flag = 1;
        if (Obj_UpdateMessageWindow(o) != 0) {
            Obj_DestroyById((s32 *)((u8 *)o + 8));
            flag = 0;
        }
        break;
    case 1:
        dx = -2;
        dy = -1;
        if (o->f388 == 0) flag = 1;
        if (Obj_UpdateFramedWindow(o) != 0) {
            Obj_DestroyById((s32 *)((u8 *)o + 8));
            flag = 0;
        }
        break;
    case 2:
        dx = -2;
        dy = -1;
        flag = 1;
        if (Obj_UpdateListWindow(o) != 0) {
            Obj_DestroyById((s32 *)((u8 *)o + 8));
            flag = 0;
        }
        break;
    case 3:
        break;
    }
    if (o->fl != 0 && o->st == 5) Obj_DestroyById(o->f268);
    if (flag != 0 && gObjManager.cnt < 3 && o->st != 5) {
        s32 scale = o->scale;
        s32 n = gObjManager.cnt++;
        R *r = &gObjBoundsRectangles[n];
        s32 x0, x1, y0, y1, hx, hy, p, q;
        s16 cx, cy;
        r->x0 = o->x + dx;
        r->y0 = o->y + dy;
        r->x1 = o->x + o->w - dx;
        r->y1 = o->y + o->h - dy;
        if (r->x0 > r->x1) r->x0 = r->x1;
        if (r->y0 > r->y1) r->y0 = r->y1;
        x0 = r->x0;
        x1 = r->x1;
        y0 = r->y0;
        y1 = r->y1;
        x1 = (x1 - x0) << 15;
        y1 = (y1 - y0) << 15;
        cx = x0 + (x1 >> 16);
        hx = x1 >> 16;
        cy = y0 + (y1 >> 16);
        hy = y1 >> 16;
        p = hx * scale >> 12;
        r->x0 = cx - p;
        q = hy * scale >> 12;
        r->x1 = p + cx;
        r->y0 = cy - q;
        r->y1 = q + cy;
    }
    o = next;
cond:
    if (o != 0) goto body;
}
