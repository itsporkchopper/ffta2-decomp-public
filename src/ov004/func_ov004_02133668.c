#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern u8 *data_ov004_0213e0c0;
extern void func_ov004_021337f0(Node *n);
extern void SpriteAnim_FreeManager(u8 *a);
extern void SpriteResource_FreeCache(u8 *a);
extern void Task_Kill(u32 a);
extern void Mem_Free(u8 *a);
void func_ov004_02133668(void) {
    Node *n;
    Node *next;
    if (data_ov004_0213e0c0 == 0) return;
    n = *(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8);
    goto cond;
body:
    next = n->next;
    func_ov004_021337f0(n);
    n = next;
cond:
    if (n != 0) goto body;
    SpriteAnim_FreeManager(data_ov004_0213e0c0 + 0x1ec + 0x3c00);
    SpriteResource_FreeCache(data_ov004_0213e0c0);
    Task_Kill(*(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4dc));
    Task_Kill(*(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4e0));
    Mem_Free(data_ov004_0213e0c0);
    data_ov004_0213e0c0 = 0;
}
