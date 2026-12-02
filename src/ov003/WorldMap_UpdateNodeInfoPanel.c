#include "world_map_state.h"
#include "ui_object.h"
typedef struct { s16 horizontalAnchor; s16 b; u8 pad[0x154 - 4]; s32 horizontalAlignment; u8 pad2[0x160 - 0x158]; } WorldMapNodeLabelInputAccess;
extern WorldMapState *gWorldMap;
extern void WorldMap_DestroyNodeLabel(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(s32 visible);
extern void WorldMap_LoadNodeGraTexture(s32 idx, u32 self);
extern u32 EventScript_GetSavedEventState(void);
extern void Text_InitMessageInput(u32 a, WorldMapNodeLabelInputAccess *b);
extern s16 TextObject_CreateWithGlyphUpload(WorldMapNodeLabelInputAccess *textParameters);
extern u32 MenuWidget_FindNodeInfoMessageEntry(u32 x);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
extern void UiText_SetString(UiElement *o, u32 t, u32 c);
extern u32 Text_GetNextSegment(u32 encodedText);
void WorldMap_UpdateNodeInfoPanel(u8 *nodeRangeEntry, u32 loadTaskContext)
{
    s32 currentInfoNodeIndex = gWorldMap->infoNodeIndex;
    s32 cachedInfoNodeIndex = gWorldMap->cachedInfoNodeIndex;
    if (cachedInfoNodeIndex != currentInfoNodeIndex && currentInfoNodeIndex >= 0) {
        s32 labelMessageId;
        s32 infoMessageId;
        u32 textSegment;
        s32 nodeId;
        UiElement *firstTextElement;
        UiElement *secondTextElement;
        UiElement *thirdTextElement;
        UiElement *fourthTextElement;
        u32 messageLookupResult;
        WorldMapNodeLabelInputAccess labelInput;
        nodeId = currentInfoNodeIndex + nodeRangeEntry[1];
        WorldMap_DestroyNodeLabel(0);
        gWorldMap->cachedInfoNodeIndex = gWorldMap->infoNodeIndex;
        labelMessageId = nodeId + 0x1388;
        if (nodeId == 0x29) {
            if (EventScript_GetSavedEventState() < 0x14a) {
                labelMessageId = 0x1412;
            }
        }
        Text_InitMessageInput((u16)(s16)labelMessageId, &labelInput);
        labelInput.horizontalAnchor = 0x80;
        labelInput.b = gWorldMap->nodeInfoPanelValue - 1;
        labelInput.horizontalAlignment = 1;
        gWorldMap->nodeLabelTextObjectId = TextObject_CreateWithGlyphUpload(&labelInput);
        messageLookupResult = MenuWidget_FindNodeInfoMessageEntry(nodeId & 0xff);
        if (messageLookupResult == 0xffff) {
            infoMessageId = nodeId + 0xe8 + 0x8000;
        } else {
            infoMessageId = messageLookupResult + 0xb8 + 0x8800;
        }
        firstTextElement = UiElement_FindById(&((UiObj *)gWorldMap->nodeInfoPanel)->elementStorage, 0xb);
        secondTextElement = UiElement_FindById(&((UiObj *)gWorldMap->nodeInfoPanel)->elementStorage, 0xe);
        thirdTextElement = UiElement_FindById(&((UiObj *)gWorldMap->nodeInfoPanel)->elementStorage, 0xf);
        fourthTextElement = UiElement_FindById(&((UiObj *)gWorldMap->nodeInfoPanel)->elementStorage, 0x10);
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
        gWorldMap->nodePanelShown = 1;
        WorldMap_SetNodeInfoPanelVisible(1);
        WorldMap_LoadNodeGraTexture(gWorldMap->infoNodeIndex, loadTaskContext);
    }
    if (gWorldMap->infoNodeIndex < 0) {
        WorldMap_DestroyNodeLabel(0);
        if (gWorldMap->nodePanelVisibilityRequest != 0) {
            gWorldMap->nodePanelVisibilityRequest = 0;
            gWorldMap->nodePanelShown = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        gWorldMap->cachedInfoNodeIndex = -1;
    }
}
