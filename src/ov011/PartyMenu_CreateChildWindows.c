#include "types.h"

extern void PartyMenu_HandleUnitEntryOverlayMessage(void);
extern void PartyMenu_HandleUnitRecordActionMessage(void);
extern void PartyMenu_HandleUnitSortAndReorderMessage(void);
extern void PartyMenu_HandleEquipmentMessage(void);
extern void PartyMenu_BuildEquipmentSlotRows(void);
extern void PartyMenu_ProcessEquipmentConfirmation(void);
extern void PartyMenu_ProcessEquipmentSlotRemovalRequest(void);
extern void PartyMenu_PrepareEquipmentComparisonList(void);
extern void PartyMenu_UpdateComparisonItemAndHelp(void);
extern void PartyMenu_ProcessEquipmentSlotSelection(void);
extern void PartyMenu_UpdateEquipmentSlotRow(void);
extern void PartyMenu_BuildAbilityCategoryRows(void);
extern void PartyMenu_PrepareAbilityCategoryWindow(void);
extern void PartyMenu_UpdateAbilityCategoryAndHelp(void);
extern void PartyMenu_ProcessAbilityCategorySelection(void);
extern void PartyMenu_ProcessAbilityCategoryClearConfirmation(void);
extern void PartyMenu_ProcessAbilityCategoryClearRequest(void);
extern void PartyMenu_UpdateAbilityCategoryRow(void);
extern void PartyMenu_BuildUnitFlagRows(void);
extern void PartyMenu_UpdateUnitFlagSelectionHelp(void);
extern void PartyMenu_UpdateUnitFlagRow(void);
extern void PartyMenu_HandleListMessage(void);
extern void PartyMenu_RefreshItemLearningPreview(void);
extern void PartyMenu_UpdateItemLearningHelp(void);
extern void PartyMenu_UpdateItemLearningRow(void);
extern void PartyMenu_PrepareAbilityListWindow(void);
extern void PartyMenu_ClearAbilityListLabel(void);
extern void PartyMenu_UpdateAbilitySlotHelp(void);
extern void PartyMenu_ProcessAbilitySlotConfirmation(void);
extern void PartyMenu_ProcessAbilitySlotSelection(void);
extern void PartyMenu_UpdateAbilityListRow(void);
extern void PartyMenu_UpdateAlternateAbilityListRow(void);
extern void PartyMenu_HandlePreviewListMessage(void);
extern void PartyMenu_PrepareBankedItemListWindow(void);
extern void PartyMenu_UpdateBankedItemSelectionPreview(void);
extern void PartyMenu_ProcessBankedItemConfirmation(void);
extern void PartyMenu_ProcessBankedItemSelection(void);
extern void PartyMenu_UpdateBankedItemRow(void);
extern void PartyMenu_HandleBankedListMessage(void);
extern void PartyMenu_InitializeBankTabsPanel(void);
extern void PartyMenu_ReleaseBankedPanelResources(void);
extern void PartyMenu_InitializeBankedItemHelpPanel(void);
extern void PartyMenu_HandleBankedPanelMessage(void);
extern void PartyMenu_BuildAbilityGroupRows(void);
extern void PartyMenu_ClearAbilityGroupLabel(void);
extern void PartyMenu_UpdateAbilityGroupAndHelp(void);
extern void PartyMenu_ApplyAbilityGroupSelection(void);
extern void PartyMenu_UpdateAbilityGroupRow(void);
extern void PartyMenu_HandleAbilityGroupListMessage(void);
extern void PartyMenu_BuildUnitTypeRows(void);
extern void PartyMenu_UpdateComparisonStatsAndHelp(void);
extern void PartyMenu_ProcessUnitTypeSelection(void);
extern void PartyMenu_UpdateUnitTypeRow(void);
extern void PartyMenu_HandleUnitTypeListMessage(void);
extern void PartyMenu_InitializeUnitTypeListWindow(void);
extern void PartyMenu_InitializeUnitFlagListWindow(void);
extern void PartyMenu_ClearBankTabLabel(void);
extern void PartyMenu_ClearItemNameLabel(void);

typedef struct {
    u32 partyMenuContextAddress;
    u16 layoutId;
    u16 listElementId;
    u16 transitionPresetIndex;
    u8 ba;
    u8 bb;
    u32 layoutResourceAddress;
    void *prepareCallback;
    void *cleanupCallback;
    void *selectionOrHelpCallback;
    void *confirmationCallback;
    void *unitCycleRefreshCallback;
    void *auxiliaryActionCallback;
    void *windowResultCallback;
    void *rowDrawCallback;
} PartyMenuChildWindowConfig;

typedef struct {
    s32 a;
    PartyMenuChildWindowConfig *configuration;
    s32 b;
} PartyMenuChildCreationMessage;

typedef struct PartyMenuChildLinkAccessView {
    u8 pad0[0x1cc];
    struct PartyMenuChildLinkAccessView *bankedItemHelpPanel;
    struct PartyMenuChildLinkAccessView *bankTabsPanel;
    struct PartyMenuChildLinkAccessView *bankedItemListWindow;
} PartyMenuChildLinkAccessView;

typedef struct {
    u8 pad0[0x78];
    u32 listLayoutResourceAddress;
    u32 bankedLayoutResourceAddress;
    u32 w80;
    u32 w84;
    PartyMenuChildLinkAccessView *equipmentSlotListWindow;
    PartyMenuChildLinkAccessView *abilityCategoryWindow;
    PartyMenuChildLinkAccessView *unitFlagWindow;
    PartyMenuChildLinkAccessView *unitRecordActionWindow;
    PartyMenuChildLinkAccessView *unitSortAndReorderWindow;
    PartyMenuChildLinkAccessView *unitTypeWindow;
    PartyMenuChildLinkAccessView *itemLearningPreviewWindow;
    PartyMenuChildLinkAccessView *bankedItemListWindow;
    PartyMenuChildLinkAccessView *bankTabsPanel;
    PartyMenuChildLinkAccessView *bankedItemHelpPanel;
    PartyMenuChildLinkAccessView *wb0;
    PartyMenuChildLinkAccessView *abilityListWindow;
    PartyMenuChildLinkAccessView *abilityGroupListWindow;
    PartyMenuChildLinkAccessView *alternateAbilityListWindow;
    PartyMenuChildLinkAccessView *equipmentWindow;
    PartyMenuChildLinkAccessView *unitEntryOverlayWindow;
} PartyMenuChildWindowOwnerPrefixView;

extern s32 PartyMenu_GetEntryMode(void);
extern void MI_CpuFill8(void *, s32, s32);
extern PartyMenuChildLinkAccessView *UiObj_Create(s32, s32, void *, PartyMenuChildCreationMessage *);

void PartyMenu_CreateChildWindows(PartyMenuChildWindowOwnerPrefixView *self) {
    PartyMenuChildWindowConfig windowConfiguration;
    PartyMenuChildCreationMessage creationMessage;
    PartyMenuChildLinkAccessView *bankedItemListWindow;
    PartyMenuChildLinkAccessView *bankedItemHelpPanel;
    PartyMenuChildLinkAccessView *bankTabsPanel;
    creationMessage.a = 0;
    creationMessage.b = 0;
    creationMessage.configuration = &windowConfiguration;
    if (PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 0;
        windowConfiguration.listElementId = 0xc;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.ba = 1;
        windowConfiguration.prepareCallback = PartyMenu_PrepareEquipmentComparisonList;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateComparisonItemAndHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateEquipmentSlotRow;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessEquipmentSlotSelection;
        windowConfiguration.unitCycleRefreshCallback = PartyMenu_BuildEquipmentSlotRows;
        windowConfiguration.auxiliaryActionCallback = PartyMenu_ProcessEquipmentSlotRemovalRequest;
        windowConfiguration.windowResultCallback = PartyMenu_ProcessEquipmentConfirmation;
        self->equipmentSlotListWindow = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &creationMessage);
    }
    MI_CpuFill8(&windowConfiguration, 0, 0x30);
    windowConfiguration.partyMenuContextAddress = (u32)self;
    windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
    windowConfiguration.layoutId = 0x10;
    windowConfiguration.listElementId = 0xb;
    windowConfiguration.ba = 1;
    windowConfiguration.transitionPresetIndex = 0;
    windowConfiguration.prepareCallback = PartyMenu_RefreshItemLearningPreview;
    windowConfiguration.cleanupCallback = PartyMenu_ClearItemNameLabel;
    windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateItemLearningHelp;
    windowConfiguration.rowDrawCallback = PartyMenu_UpdateItemLearningRow;
    self->itemLearningPreviewWindow = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &creationMessage);
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 7) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->bankedLayoutResourceAddress;
        windowConfiguration.layoutId = 0x11;
        windowConfiguration.listElementId = 0xb;
        windowConfiguration.transitionPresetIndex = 3;
        windowConfiguration.prepareCallback = PartyMenu_PrepareBankedItemListWindow;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateBankedItemSelectionPreview;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateBankedItemRow;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessBankedItemSelection;
        windowConfiguration.windowResultCallback = PartyMenu_ProcessBankedItemConfirmation;
        self->bankedItemListWindow = UiObj_Create(0, 0x220, PartyMenu_HandleBankedListMessage, &creationMessage);
        bankedItemListWindow = self->bankedItemListWindow;
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->bankedLayoutResourceAddress;
        windowConfiguration.layoutId = 0x13;
        windowConfiguration.listElementId = 0xffff;
        windowConfiguration.transitionPresetIndex = 4;
        windowConfiguration.prepareCallback = PartyMenu_InitializeBankedItemHelpPanel;
        windowConfiguration.cleanupCallback = PartyMenu_ReleaseBankedPanelResources;
        self->bankedItemHelpPanel = UiObj_Create(0, 0x220, PartyMenu_HandleBankedPanelMessage, &creationMessage);
        bankedItemHelpPanel = self->bankedItemHelpPanel;
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->bankedLayoutResourceAddress;
        windowConfiguration.layoutId = 0x10;
        windowConfiguration.listElementId = 0xffff;
        windowConfiguration.transitionPresetIndex = 2;
        windowConfiguration.prepareCallback = PartyMenu_InitializeBankTabsPanel;
        windowConfiguration.cleanupCallback = PartyMenu_ClearBankTabLabel;
        windowConfiguration.bb = 1;
        bankTabsPanel = UiObj_Create(0, 0x220, PartyMenu_HandleBankedPanelMessage, &creationMessage);
        self->bankTabsPanel = bankTabsPanel;
        bankedItemListWindow->bankedItemHelpPanel = bankedItemHelpPanel;
        bankedItemListWindow->bankTabsPanel = bankTabsPanel;
        bankedItemHelpPanel->bankedItemListWindow = bankedItemListWindow;
        bankTabsPanel->bankedItemListWindow = bankedItemListWindow;
    }
    if (PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 2;
        windowConfiguration.listElementId = 0xb;
        windowConfiguration.ba = 1;
        windowConfiguration.prepareCallback = PartyMenu_PrepareAbilityCategoryWindow;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateAbilityCategoryAndHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateAbilityCategoryRow;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessAbilityCategorySelection;
        windowConfiguration.unitCycleRefreshCallback = PartyMenu_BuildAbilityCategoryRows;
        windowConfiguration.auxiliaryActionCallback = PartyMenu_ProcessAbilityCategoryClearRequest;
        windowConfiguration.windowResultCallback = PartyMenu_ProcessAbilityCategoryClearConfirmation;
        self->abilityCategoryWindow = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 9;
        windowConfiguration.listElementId = 0xb;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.prepareCallback = PartyMenu_PrepareAbilityListWindow;
        windowConfiguration.cleanupCallback = PartyMenu_ClearAbilityListLabel;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateAbilitySlotHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateAbilityListRow;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessAbilitySlotSelection;
        windowConfiguration.windowResultCallback = 0;
        self->abilityListWindow = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 0x12;
        windowConfiguration.listElementId = 0xc;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.prepareCallback = PartyMenu_PrepareAbilityListWindow;
        windowConfiguration.cleanupCallback = PartyMenu_ClearAbilityListLabel;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateAbilitySlotHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateAlternateAbilityListRow;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessAbilitySlotSelection;
        windowConfiguration.windowResultCallback = PartyMenu_ProcessAbilitySlotConfirmation;
        self->alternateAbilityListWindow = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 0x12;
        windowConfiguration.listElementId = 0xc;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.prepareCallback = PartyMenu_BuildAbilityGroupRows;
        windowConfiguration.cleanupCallback = PartyMenu_ClearAbilityGroupLabel;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateAbilityGroupAndHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateAbilityGroupRow;
        windowConfiguration.confirmationCallback = PartyMenu_ApplyAbilityGroupSelection;
        self->abilityGroupListWindow = UiObj_Create(0, 0x220, PartyMenu_HandleAbilityGroupListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 0xe;
        windowConfiguration.listElementId = 0xb;
        windowConfiguration.ba = 1;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.prepareCallback = PartyMenu_InitializeUnitFlagListWindow;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateUnitFlagSelectionHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateUnitFlagRow;
        windowConfiguration.unitCycleRefreshCallback = PartyMenu_BuildUnitFlagRows;
        self->unitFlagWindow = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&windowConfiguration, 0, 0x30);
        windowConfiguration.partyMenuContextAddress = (u32)self;
        windowConfiguration.layoutResourceAddress = self->listLayoutResourceAddress;
        windowConfiguration.layoutId = 0xb;
        windowConfiguration.listElementId = 0xb;
        windowConfiguration.transitionPresetIndex = 0;
        windowConfiguration.ba = 1;
        windowConfiguration.prepareCallback = PartyMenu_InitializeUnitTypeListWindow;
        windowConfiguration.selectionOrHelpCallback = PartyMenu_UpdateComparisonStatsAndHelp;
        windowConfiguration.rowDrawCallback = PartyMenu_UpdateUnitTypeRow;
        windowConfiguration.confirmationCallback = PartyMenu_ProcessUnitTypeSelection;
        windowConfiguration.unitCycleRefreshCallback = PartyMenu_BuildUnitTypeRows;
        self->unitTypeWindow = UiObj_Create(0, 0x220, PartyMenu_HandleUnitTypeListMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() != 3 && PartyMenu_GetEntryMode() != 6 && PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        self->unitRecordActionWindow = UiObj_Create(0, 0x98, PartyMenu_HandleUnitRecordActionMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        self->unitSortAndReorderWindow = UiObj_Create(0, 0x5a4, PartyMenu_HandleUnitSortAndReorderMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 5) {
        self->equipmentWindow = UiObj_Create(0, 0xa0, PartyMenu_HandleEquipmentMessage, &creationMessage);
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 7) {
        return;
    }
    self->unitEntryOverlayWindow = UiObj_Create(0, 0x8c, PartyMenu_HandleUnitEntryOverlayMessage, &creationMessage);
}
