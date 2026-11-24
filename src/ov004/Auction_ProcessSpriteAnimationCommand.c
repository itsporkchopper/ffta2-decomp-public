#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 id; u8 *obj; };
typedef struct { u8 pad[0x10]; u32 flags; u16 a; u16 b; } Cmd;
typedef struct { u8 pad[0x38]; u16 f38; u16 f3a; u8 key[0x54]; Node *list90; Node *list94; Node *cur; } Ctx;
extern Node *Auction_FindOrRecycleSpriteCacheEntry(u8 *a, Ctx *c);
extern Node *List_FindByKey(Node *l, u32 k);
extern Node *List_Remove(Node *l, void *k);
extern Node *List_Prepend(Node *l, void *k);
extern void SpriteAnim_SetDirection(u8 *o, u32 v);
extern void SpriteAnim_SetFrame(u8 *o, u32 v);
extern void SpriteAnim_SetPaused(u8 *o, u32 v);
extern BOOL func_02040040(u8 *o);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *SpriteAnim_Create(u8 *a, u32 b, u32 c, u32 d, u32 e);
extern void func_0203e0e0(u8 *a, u8 *o);
extern void func_0203f4bc(u8 *a, u8 *o1, u8 *o2);
static inline BOOL bit2(u32 x) { return (x & 2) != 0; }
BOOL Auction_ProcessSpriteAnimationCommand(u8 *a, Ctx *c, Cmd *cmd) {
    Node *n;
    if (c->cur != 0) {
        c->cur->obj[0x5b] = c->f3a;
        if (c->cur->id == cmd->a) {
            if (c->cur->obj[0x142] != cmd->b) {
                SpriteAnim_SetDirection(c->cur->obj, cmd->b & 0xff);
                return 0;
            }
            SpriteAnim_SetFrame(c->cur->obj, 0);
            SpriteAnim_SetPaused(c->cur->obj, (cmd->flags & 1) ? 1 : 0);
            *(u32 *)(c->cur->obj + 0x144) &= ~0x400;
            if (((cmd->flags & 2) ? 1 : 0) != 0) {
                *(u32 *)(c->cur->obj + 0x144) |= 0x400;
            }
            return func_02040040(c->cur->obj);
            return 0;
        }
    }
    n = List_FindByKey(c->list94, cmd->a);
    if (n == 0) {
        n = Auction_FindOrRecycleSpriteCacheEntry(a, c);
        MI_CpuFill8(n, 0, 0x14);
        n->used = n->used + 1;
        c->list94 = List_Prepend(c->list94, n);
        n->id = cmd->a;
        n->obj = SpriteAnim_Create(a + 0x1ec + 0x3c00, c->f38, cmd->a, 1, 0);
        SpriteAnim_SetDirection(n->obj, cmd->b & 0xff);
        n->obj[0x142] = cmd->b;
        func_0203e0e0(a + 0x1ec + 0x3c00, n->obj);
    }
    n->obj[0x5b] = c->f3a;
    if (c->cur != 0) {
        *(u32 *)(c->cur->obj + 0x144) &= ~1;
        func_0203f4bc(a + 0x1ec + 0x3c00, n->obj, c->cur->obj);
    }
    c->cur = n;
    *(u32 *)(n->obj + 0x144) |= 1;
    SpriteAnim_SetDirection(c->cur->obj, cmd->b & 0xff);
    c->list94 = List_Remove(c->list94, c->cur);
    c->list94 = List_Prepend(c->list94, c->cur);
    if (List_FindByKey(*(Node **)(c->cur->obj + 0x150), (u32)c->key) == 0) {
        *(Node **)(c->cur->obj + 0x150) = List_Prepend(*(Node **)(c->cur->obj + 0x150), c->key);
    }
    return 0;
}
