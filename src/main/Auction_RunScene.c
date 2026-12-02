#include "types.h"

typedef struct AuctionSceneTaskContextView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSceneTaskContextView;
extern char abs_00000004[];
extern void Overlay_LoadSlot(s32 overlayId);
extern void Auction_Main(void *task);
extern void Overlay_UnloadCurrent(void);
extern s32 EventScript_QueueSceneEntry(s32 entryIndex);
extern void Scene_RequestChange(u32 sceneId);

void Auction_RunScene(AuctionSceneTaskContextView *taskContext)
{
    Overlay_LoadSlot((s32)abs_00000004);
    Auction_Main(taskContext);
    Overlay_UnloadCurrent();
    Scene_RequestChange(EventScript_QueueSceneEntry(2));
    for (;;) {
        taskContext->yieldCallback(1);
    }
}
