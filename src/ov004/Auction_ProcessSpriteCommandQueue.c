#include "auction_state.h"
extern void *List_Remove(void *l, void *k);
extern BOOL Auction_ProcessSpriteAnimationCommand(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context, AuctionSpriteCommand *command);
extern BOOL SpriteAnim_IsLooping(SpriteAnimation *animation);
extern BOOL SpriteAnim_IsFinished(SpriteAnimation *animation);
void Auction_ProcessSpriteCommandQueue(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context) {
    AuctionSpriteCommand *command = context->commands;
    AuctionSpriteCommand *nextCommand;
    goto cond;
body:
    nextCommand = command->next;
    switch (command->commandKind) {
    case 0:
        if (Auction_ProcessSpriteAnimationCommand(spriteSystem, context, command) == 0) return;
        break;
    case 1:
        if (context->currentSpriteEntry != 0) {
            if (SpriteAnim_IsLooping(context->currentSpriteEntry->animation) != 0) {
                context->currentSpriteEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_LOOPING;
            }
            if (SpriteAnim_IsFinished(context->currentSpriteEntry->animation) == 0) return;
        }
        break;
    }
    command->inUse = 0;
    context->commands = List_Remove(context->commands, command);
    command = nextCommand;
cond:
    if (command != 0) goto body;
}
