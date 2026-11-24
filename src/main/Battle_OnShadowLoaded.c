#include "types.h"
extern void func_02057a5c(void *a, s32 *b);
extern void func_02057a78(void *a, s32 b, void *c);
extern void func_02057ad8(void *a, void *b, s32 c, s32 d);
extern void Mem_Free(void *p);
typedef struct { u8 pad[0xc]; void (*yield)(s32); } M;
typedef struct { u8 pad[0x14]; void *data; u8 pad2[0xc]; u8 *battleContext; } O;
void Battle_OnShadowLoaded(O *request, M *task)
{
    u8 *battleContext;
    void *spriteResource;
    s32 textureAddress;
    s32 *w;
    spriteResource = request->data;
    battleContext = request->battleContext;
    func_02057a5c(spriteResource, &textureAddress);
    func_02057a78(spriteResource, textureAddress, task);
    for (;;) {
        w = *(s32 **)(battleContext + 0xc454);
        if (w != 0) break;
        task->yield(1);
    }
    func_02057ad8(battleContext + 0x9db8, spriteResource, textureAddress, w[2]);
    Mem_Free(request->data);
    request->data = 0;
}
