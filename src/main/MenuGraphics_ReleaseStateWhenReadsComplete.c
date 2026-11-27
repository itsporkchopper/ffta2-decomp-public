#include "types.h"
typedef struct { u8 pad[0x2e4]; u32 h; u32 f2e8; u32 g; u32 f2f0; } A;
typedef struct { u8 pad[0x508]; u32 h; u32 f50c; u32 g; u8 p2[0x520 - 0x514]; } B;
typedef struct { u32 h; u32 g; } C;
typedef struct { u8 p0[0x90]; A a[0x18]; u8 p1[0x4778 - 0x90 - 0x18 * 0x2f4]; B b[3]; u8 p2[0x56dc - 0x4778 - 3 * 0x520]; C c[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void Mem_FreeThunk(u32);
extern void ResourceHeap_Free(s32, void *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_ReleaseStateWhenReadsComplete(void)
{
    A *a;
    B *b;
    C *c;
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return 1;
    i = 0;
    goto cond_a;
body_a:
    {
        a = &gMenuGraphicsUnitResourceState->a[i];
        if (a->h != 0) {
            if (FileEntry_IsDone(a->h) != 0) {
            FileEntry_Close(a->h);
            a->h = 0;
            if (a->g != 0) {
                Mem_FreeThunk(a->g);
                a->g = 0;
            }
            } else { return 0; }
        } else if (a->g != 0) {
            Mem_FreeThunk(a->g);
            a->g = 0;
        }
    }
    i++;
cond_a:
    if (i < 0x18) goto body_a;
    i = 0;
    goto cond_b;
body_b:
    {
        b = &gMenuGraphicsUnitResourceState->b[i];
        if (b->h != 0) {
            if (FileEntry_IsDone(b->h) != 0) {
            FileEntry_Close(b->h);
            b->h = 0;
            if (b->g != 0) {
                Mem_FreeThunk(b->g);
                b->g = 0;
            }
            } else { return 0; }
        } else if (b->g != 0) {
            Mem_FreeThunk(b->g);
            b->g = 0;
        }
    }
    i++;
cond_b:
    if (i < 3) goto body_b;
    i = 0;
    goto cond_c;
body_c:
    {
        c = &gMenuGraphicsUnitResourceState->c[i];
        if (c->h != 0) {
            if (FileEntry_IsDone(c->h) != 0) {
            FileEntry_Close(c->h);
            c->h = 0;
            if (c->g != 0) {
                Mem_FreeThunk(c->g);
                c->g = 0;
            }
            } else { return 0; }
        } else if (c->g != 0) {
            Mem_FreeThunk(c->g);
            c->g = 0;
        }
    }
    i++;
cond_c:
    if (i < 0x18) goto body_c;
    ResourceHeap_Free(4, gMenuGraphicsUnitResourceState);
    gMenuGraphicsUnitResourceState = 0;
    return 1;
}
