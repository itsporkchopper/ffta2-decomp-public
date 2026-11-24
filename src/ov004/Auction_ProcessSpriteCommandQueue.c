#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 kind; u8 *obj; };
typedef struct { u8 pad[0x90]; Node *commands; Node *head94; Node *currentSpriteEntry; } Ctx;
extern Node *List_Remove(Node *l, void *k);
extern BOOL Auction_ProcessSpriteAnimationCommand(u8 *a, Ctx *c, Node *n);
extern BOOL SpriteAnim_IsLooping(u8 *o);
extern BOOL SpriteAnim_IsFinished(u8 *o);
void Auction_ProcessSpriteCommandQueue(u8 *spriteSystem, Ctx *context) {
    Node *command = context->commands;
    Node *nextCommand;
    goto cond;
body:
    nextCommand = command->next;
    switch (command->kind) {
    case 0:
        if (Auction_ProcessSpriteAnimationCommand(spriteSystem, context, command) == 0) return;
        break;
    case 1:
        if (context->currentSpriteEntry != 0) {
            if (SpriteAnim_IsLooping(context->currentSpriteEntry->obj) != 0) {
                *(u32 *)(context->currentSpriteEntry->obj + 0x144) &= ~0x400;
            }
            if (SpriteAnim_IsFinished(context->currentSpriteEntry->obj) == 0) return;
        }
        break;
    }
    command->used = 0;
    context->commands = List_Remove(context->commands, command);
    command = nextCommand;
cond:
    if (command != 0) goto body;
}
