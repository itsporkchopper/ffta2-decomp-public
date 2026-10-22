#include "types.h"

typedef struct {
    s32 x, y, z;
} Vec;

extern void func_02002e84(Vec *src, Vec *dst);
extern void func_02002da0(Vec *a, Vec *b, Vec *dst);
extern s32 func_02002d64(Vec *a, Vec *b);

void func_02001db8(Vec *pos, Vec *up, Vec *target, s32 *dst) {
    Vec v;
    Vec m;
    Vec w;

    v.x = pos->x - target->x;
    v.y = pos->y - target->y;
    v.z = pos->z - target->z;
    func_02002e84(&v, &v);
    func_02002da0(up, &v, &m);
    func_02002e84(&m, &m);
    func_02002da0(&v, &m, &w);
    dst[0] = m.x;
    dst[1] = w.x;
    dst[2] = v.x;
    dst[3] = m.y;
    dst[4] = w.y;
    dst[5] = v.y;
    dst[6] = m.z;
    dst[7] = w.z;
    dst[8] = v.z;
    dst[9] = -func_02002d64(pos, &m);
    dst[10] = -func_02002d64(pos, &w);
    dst[11] = -func_02002d64(pos, &v);
}
