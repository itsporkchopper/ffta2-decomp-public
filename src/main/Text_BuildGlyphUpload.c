#include "types.h"

extern u32 Text_CountExpandedUnits(u8 *p);
extern u8 *Mem_AllocSigned(s32 n, s32 size);
extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern u8 *Text_GetControlArgument(u8 *p);
extern u8 *func_020fa2ac(u8 *p, s32 v);
extern u32 Text_GetLineLength(void);
extern s32 func_020845c8(void);
extern void func_020845e8(s32 c, u8 *dst, s32 n, s32 h);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_02083460(s32 v);
extern void TransferQueue_Push(s32 a, void *b, void *c, s32 d);
extern void Mem_FreeThunk(void *p);
extern void GraphicsTransfer_QueueBuffer(void *a, void *b, s32 n, s32 f);

u8 *Text_BuildGlyphUpload(void *x, u8 *p, s32 unused, s32 flag)
{
    u32 j;
    s32 c;
    s32 i;
    s32 size;
    u32 k;
    u8 *dst;
    u8 *buf;
    s32 h;
    u8 *t;
    u32 n;
    u32 cnt;
    n = Text_CountExpandedUnits(p);
    size = n << 6;
    buf = Mem_AllocSigned(5, size);
    dst = buf;
    k = 0;
    i = 0;
    goto cond;
body:
    c = p[i];
    if (Text_IsControlCode(c) != 0) {
        if (Text_ControlCodeEquals(c, 10) != 0) {
            t = func_020fa2ac(Text_GetControlArgument(p + i), 0);
            cnt = Text_GetLineLength();
            h = func_020845c8();
            j = 0;
            goto jc;
        jb:
            func_020845e8(t[j], dst, 0x40, h);
            dst += 0x40;
            k++;
            j++;
        jc:
            if (j < cnt) goto jb;
        } else if (Text_ControlCodeEquals(c, 11) != 0) {
            MI_CpuFill8(dst, 0, 0x40);
            k++;
        }
        i++;
    } else {
        func_020845e8(c, dst, 0x40, func_020845c8());
        k++;
        dst += 0x40;
    }
    i++;
cond:
    if (k < n) goto body;
    if (flag != 0) {
        func_02083460(1);
        TransferQueue_Push(0, x, buf, size);
        func_02083460(0);
        Mem_FreeThunk(buf);
    } else {
        GraphicsTransfer_QueueBuffer(buf, x, size, 1);
    }
    return buf;
}
