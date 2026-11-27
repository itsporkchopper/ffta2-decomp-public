#include "types.h"
typedef struct { u8 pad0[8]; u32 pad1 : 22; u32 visible : 1; } WorldMapNodeTextElementAccess;
typedef struct { s16 horizontalAnchor; s16 b; u8 pad[0x154 - 4]; s32 horizontalAlignment; u8 pad2[0x160 - 0x158]; } WorldMapNodeLabelInputAccess;
typedef struct {
    u8 pad0[0x108]; s16 nodeIndex; s16 cachedNodeIndex;
    u8 pad1[0x164 - 0x10c]; u8 *nodeInfoPanel;
    u8 pad2[0x8390 - 0x168]; s8 nodePanelVisibilityRequest; u8 pad3; u8 f392;
    u8 pad4[0x846c - 0x8393]; s32 n;
} WorldMapNodeInfoAccess;
extern WorldMapNodeInfoAccess *gWorldMap;
extern void WorldMap_DestroyNodeLabel(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(s32 v);
extern void WorldMap_LoadNodeGraTexture(s32 a, u32 b);
extern u32 EventScript_GetSavedEventState(void);
extern void Text_InitMessageInput(u32 a, WorldMapNodeLabelInputAccess *b);
extern s16 TextObject_CreateWithGlyphUpload(WorldMapNodeLabelInputAccess *b);
extern u32 MenuWidget_FindNodeInfoMessageEntry(u32 a);
extern WorldMapNodeTextElementAccess *UiElement_FindById(u8 *a, u32 b);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern void UiText_SetString(WorldMapNodeTextElementAccess *o, u32 t, u32 c);
extern u32 Text_GetNextSegment(u32 t);
void WorldMap_UpdateNodeInfoPanel(u8 *nodeRangeEntry, u32 loadTaskContext)
{
    s32 cur = gWorldMap->nodeIndex;
    s32 prev = gWorldMap->cachedNodeIndex;
    if (prev != cur && cur >= 0) {
        s32 labelMessageId;
        s32 infoMessageId;
        u32 textSegment;
        s32 nodeId;
        WorldMapNodeTextElementAccess *firstTextElement;
        WorldMapNodeTextElementAccess *secondTextElement;
        WorldMapNodeTextElementAccess *thirdTextElement;
        WorldMapNodeTextElementAccess *fourthTextElement;
        u32 messageLookupResult;
        WorldMapNodeLabelInputAccess labelInput;
        nodeId = cur + nodeRangeEntry[1];
        WorldMap_DestroyNodeLabel(0);
        gWorldMap->cachedNodeIndex = gWorldMap->nodeIndex;
        labelMessageId = nodeId + 0x1388;
        if (nodeId == 0x29) {
            if (EventScript_GetSavedEventState() < 0x14a) {
                labelMessageId = 0x1412;
            }
        }
        Text_InitMessageInput((u16)(s16)labelMessageId, &labelInput);
        labelInput.horizontalAnchor = 0x80;
        labelInput.b = gWorldMap->n - 1;
        labelInput.horizontalAlignment = 1;
        *(s16 *)((u8 *)gWorldMap + 0x8388) = TextObject_CreateWithGlyphUpload(&labelInput);
        messageLookupResult = MenuWidget_FindNodeInfoMessageEntry(nodeId & 0xff);
        if (messageLookupResult == 0xffff) {
            infoMessageId = nodeId + 0xe8 + 0x8000;
        } else {
            infoMessageId = messageLookupResult + 0xb8 + 0x8800;
        }
        firstTextElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xb);
        secondTextElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xe);
        thirdTextElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xf);
        fourthTextElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0x10);
        textSegment = Msg_GetString((u16)infoMessageId, 0, 0);
        UiText_SetString(firstTextElement, textSegment, 0);
        firstTextElement->visible = 1;
        if (textSegment != 0) {
            textSegment = Text_GetNextSegment(textSegment);
        }
        secondTextElement->visible = (textSegment != 0);
        UiText_SetString(secondTextElement, textSegment, 0);
        if (textSegment != 0) {
            textSegment = Text_GetNextSegment(textSegment);
        }
        thirdTextElement->visible = (textSegment != 0);
        UiText_SetString(thirdTextElement, textSegment, 0);
        if (textSegment != 0) {
            textSegment = Text_GetNextSegment(textSegment);
        }
        fourthTextElement->visible = (textSegment != 0);
        UiText_SetString(fourthTextElement, textSegment, 0);
        gWorldMap->nodePanelVisibilityRequest = 1;
        gWorldMap->f392 = 1;
        WorldMap_SetNodeInfoPanelVisible(1);
        WorldMap_LoadNodeGraTexture(gWorldMap->nodeIndex, loadTaskContext);
    }
    if (gWorldMap->nodeIndex < 0) {
        WorldMap_DestroyNodeLabel(0);
        if (gWorldMap->nodePanelVisibilityRequest != 0) {
            gWorldMap->nodePanelVisibilityRequest = 0;
            gWorldMap->f392 = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        gWorldMap->cachedNodeIndex = -1;
    }
}
