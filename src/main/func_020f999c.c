#include "types.h"
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[16]; } M44;
extern s16 data_02114774[];
extern u8 data_02131bec[];
extern void func_0200213c(M44 *, s32, s32);
extern void func_02002160(M44 *, s32, s32);
extern void func_02002184(M44 *, s32, s32);
extern void func_02001ec0(void *);
extern void func_02001f20(void *, void *, s32, s32, s32);
extern void func_020021a8(M44 *, void *, void *);
extern void func_02002018(void *, void *, s32, s32, s32);
#pragma opt_propagation off
void func_020f999c(Vec s, Vec r, Vec t)
{
    M44 mx, my, mz;
    s32 y = r.y;
    s32 z = r.z;
    s32 a = ((s32)(u16)r.x >> 4) * 2;
    s32 b, c;
    s32 cs, sn;
    cs = data_02114774[a + 1]; sn = data_02114774[a];
    func_0200213c(&mx, sn, cs);
    b = ((s32)(u16)y >> 4) * 2;
    cs = data_02114774[b + 1]; sn = data_02114774[b];
    func_02002160(&my, sn, cs);
    c = ((s32)(u16)z >> 4) * 2;
    cs = data_02114774[c + 1]; sn = data_02114774[c];
    func_02002184(&mz, sn, cs);
    func_02001ec0(data_02131bec);
    func_02001f20(data_02131bec, data_02131bec, s.x, s.y, s.z);
    func_020021a8(&mx, data_02131bec, data_02131bec);
    func_020021a8(&my, data_02131bec, data_02131bec);
    func_020021a8(&mz, data_02131bec, data_02131bec);
    { u8 *p = data_02131bec; func_02002018(p, p, t.x, t.y, t.z); }
}
