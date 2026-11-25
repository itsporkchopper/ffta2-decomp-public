#include "types.h"
typedef struct { u32 a, b, c; u8 id : 6; u8 fl : 1; u8 hi : 1; } En;
typedef struct { u8 pad[0x800]; s32 f800; } Buf;
extern struct { u32 p; u32 f4; } gGraphicsTransferState;
extern void GraphicsTransfer_ExecuteEntry(En *);
extern s32 GraphicsTransferQueue_IsFull(Buf *);
extern En *GraphicsTransferQueue_GetWriteEntry(Buf *);
extern void GraphicsTransferQueue_CommitWrite(Buf *);
extern void Mem_FreeAny(u32);
BOOL GraphicsTransferQueue_Submit(Buf *buf, u32 id, u32 c, u32 d, u32 e, u32 f)
{
    if (e == 0) return 0;
    if (gGraphicsTransferState.f4 != 0) {
        En l;
        l.a = d;
        l.b = c;
        l.c = e;
        l.id = (u8)id;
        GraphicsTransfer_ExecuteEntry(&l);
        if (f != 0) Mem_FreeAny(d);
        return 1;
    } else {
        En *t;
        if (GraphicsTransferQueue_IsFull(buf) == 0) {
            t = GraphicsTransferQueue_GetWriteEntry(buf);
            t->id = (u8)id;
            t->a = d;
            t->b = c;
            t->c = e;
            t->fl = (f != 0);
            GraphicsTransferQueue_CommitWrite(buf);
            buf->f800 = buf->f800 + t->c;
            return 1;
        }
        if (f != 0) Mem_FreeAny(d);
        return 0;
    }
}
