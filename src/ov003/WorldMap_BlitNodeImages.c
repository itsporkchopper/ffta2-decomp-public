#include "types.h"

typedef struct { s16 x; s16 y; s16 w; s16 h; s8 d[1]; } Img;
typedef struct { u8 pad[0x10]; Img *img; } H;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } Obj;
typedef struct { u8 pad[0x12]; u8 f; u8 pad2[5]; } Ent;
typedef struct { u8 pad[0x140]; Ent *t; } G;
extern G *gWorldMap;
extern const char gWorldMapKakusiNodePathFmt[];
extern s32 SaveData_GetFlag(u16 a);
extern void sprintf(void *buf, const char *fmt, s32 a);
extern H *FileEntry_OpenAndRead(void *buf, s32 a);
extern s32 FileEntry_IsDone(H *h);
extern void FileEntry_Close(H *h);
extern void Mem_Free(void *p);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void WorldMap_BlitNodeImages(Obj *obj, s8 *dst, s32 w, s32 start, s32 end, void *buf)
{
    goto test;
body:
    if (gWorldMap->t[start].f != 0 && SaveData_GetFlag(start + 0x6a) != 0) {
        H *h;
        Img *im;
        s32 half;
        s32 x;
        s8 *src;
        s32 y;
        sprintf(buf, gWorldMapKakusiNodePathFmt, start);
        h = FileEntry_OpenAndRead(buf, 6);
        im = h->img;
        for (;;) {
            if (FileEntry_IsDone(h) != 0) {
                break;
            }
            obj->cb(1);
        }
        FileEntry_Close(h);
        half = w / 2;
        y = 0;
        src = im->d;
        goto ytest;
ybody:
        {
            s32 base;
            x = 0;
            base = half * (y + im->y) + im->x;
            goto xtest;
xbody:
            dst[base + x] = *src++;
            x++;
xtest:
            if (x < im->w) goto xbody;
        }
        y++;
ytest:
        if (y < im->h) goto ybody;
        Mem_Free(im);
    }
    start++;
test:
    if (start <= end) goto body;
}
