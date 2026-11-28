#include "types.h"
typedef struct S { u8 pad[4]; void (*f4)(struct S *); u8 pad2[2]; u8 fa; } S;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; S *f10; s32 f14; } E;
extern E gUiResourceLoadRequests[];
extern s32 UiResource_IsRequestFileDone(E *);
extern void UiResource_CloseRequestFile(E *);
extern void UiResource_ReleaseLoadRequest(E *);
extern void UiResource_FreeRequestBuffer(E *);
extern void UiTexture_PrepareDataAndQueueUploads(s32, s32, u32);
extern void UiResource_SetDataByteThree(s32, S *);
extern void UiResource_QueueTexturePreloads(s32, u8 *, E *);
extern s32 UiTexture_PollTransfers(s32, s32);
void UiResource_UpdateLoadRequests(void) {
    E *e;
    s32 i;
    S *s;
    e = gUiResourceLoadRequests;
    i = 0;
    goto cond;
body:
    switch (e->f8) {
    case 1:
        if (UiResource_IsRequestFileDone(e) == 0) break;
        UiResource_CloseRequestFile(e);
        switch (e->fa) {
        case 1:
            UiTexture_PrepareDataAndQueueUploads(e->f14, e->f4, e->fc);
            e->f8 = 2;
            break;
        case 2:
        case 4:
            UiResource_SetDataByteThree(e->f4, e->f10);
            if (e->fa == 4) {
                UiResource_QueueTexturePreloads(e->f4, &e->fc, e);
            }
            s = e->f10;
            if (s != 0) {
                s->fa--;
                if (s->fa == 0 && s->f4 != 0) {
                    s->f4(s);
                }
            }
            UiResource_ReleaseLoadRequest(e);
            break;
        }
        break;
    case 2:
        if (e->fa != 1 && e->fa != 3) break;
        if (UiTexture_PollTransfers(e->f14, 0) == 0) break;
        s = e->f10;
        if (s != 0) {
            s->fa--;
            if (s->fa == 0 && s->f4 != 0) {
                s->f4(s);
            }
        }
        UiResource_FreeRequestBuffer(e);
        UiResource_ReleaseLoadRequest(e);
        break;
    case 3:
        if (e->f9 != 1 && e->f9 != 2) break;
        if (UiResource_IsRequestFileDone(e) == 0) break;
        UiResource_CloseRequestFile(e);
        UiResource_FreeRequestBuffer(e);
        UiResource_ReleaseLoadRequest(e);
        break;
    }
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
}
