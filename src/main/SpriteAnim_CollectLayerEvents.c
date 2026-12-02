#include "sprite_resource.h"

typedef struct {
    u8 pad[0x10];
    s16 *commandData;
} SpriteAnimEventCommandResourcePrefixView;

s32 SpriteAnim_CollectLayerEvents(s16 *eventValuesOut, SpriteAnimation *animation, s32 layerIndex)
{
    SpriteAnimationLayer *layer = &animation->layers[layerIndex];
    s32 eventCount;
    u8 *eventCommand;
    u8 *lastCommand;
    u8 *firstEventCommand;
    s16 *commandData;
    if (layer->currentCommand == 0) return 0;
    if (layer->animationEntry == 0) return 0;
    if (layer->commandElapsed < layer->commandDuration - 1) return 0;
    commandData = ((SpriteAnimEventCommandResourcePrefixView *)layer->animationEntry)->commandData;
    eventCommand = layer->currentCommand + 0x10;
    lastCommand = (u8 *)(commandData + 2) + ((s32)commandData[0] - 1) * 16;
    if (eventCommand > lastCommand) return 0;
    firstEventCommand = 0;
    eventCount = 0;
    for (;;) {
        if (firstEventCommand == eventCommand) break;
        if (*eventCommand != 8) break;
        if (firstEventCommand == 0) firstEventCommand = eventCommand;
        if (eventValuesOut != 0) {
            eventValuesOut[eventCount] = *(s16 *)(eventCommand + 8);
        }
        eventCommand += 16;
        eventCount++;
        if (eventCommand > lastCommand) {
            if ((animation->flags & SPRITE_ANIMATION_FLAG_LOOPING) == 0) break;
            eventCommand = (u8 *)((SpriteAnimEventCommandResourcePrefixView *)layer->animationEntry)->commandData + 4;
        }
        if (*(u16 *)(eventCommand + 2) != 0) break;
    }
    return eventCount;
}
