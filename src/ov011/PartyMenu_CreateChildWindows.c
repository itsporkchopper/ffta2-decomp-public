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
    u32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u8 ba;
    u8 bb;
    u32 wc;
    void *w10;
    void *w14;
    void *w18;
    void *w1c;
    void *w20;
    void *w24;
    void *w28;
    void *w2c;
} Cfg;

typedef struct {
    s32 a;
    Cfg *c;
    s32 b;
} Hdr;

typedef struct Obj {
    u8 pad0[0x1cc];
    struct Obj *w1cc;
    struct Obj *w1d0;
    struct Obj *w1d4;
} Obj;

typedef struct {
    u8 pad0[0x78];
    u32 w78;
    u32 w7c;
    u32 w80;
    u32 w84;
    Obj *w88;
    Obj *w8c;
    Obj *w90;
    Obj *w94;
    Obj *w98;
    Obj *w9c;
    Obj *wa0;
    Obj *wa4;
    Obj *wa8;
    Obj *wac;
    Obj *wb0;
    Obj *wb4;
    Obj *wb8;
    Obj *wbc;
    Obj *wc0;
    Obj *wc4;
} Self;

extern s32 PartyMenu_GetEntryMode(void);
extern void MI_CpuFill8(void *, s32, s32);
extern Obj *UiObj_Create(s32, s32, void *, Hdr *);

void PartyMenu_CreateChildWindows(Self *self) {
    Cfg cfg;
    Hdr hdr;
    Obj *a;
    Obj *b;
    Obj *c;
    hdr.a = 0;
    hdr.b = 0;
    hdr.c = &cfg;
    if (PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 0;
        cfg.h6 = 0xc;
        cfg.h8 = 0;
        cfg.ba = 1;
        cfg.w10 = PartyMenu_PrepareEquipmentComparisonList;
        cfg.w18 = PartyMenu_UpdateComparisonItemAndHelp;
        cfg.w2c = PartyMenu_UpdateEquipmentSlotRow;
        cfg.w1c = PartyMenu_ProcessEquipmentSlotSelection;
        cfg.w20 = PartyMenu_BuildEquipmentSlotRows;
        cfg.w24 = PartyMenu_ProcessEquipmentSlotRemovalRequest;
        cfg.w28 = PartyMenu_ProcessEquipmentConfirmation;
        self->w88 = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &hdr);
    }
    MI_CpuFill8(&cfg, 0, 0x30);
    cfg.w0 = (u32)self;
    cfg.wc = self->w78;
    cfg.h4 = 0x10;
    cfg.h6 = 0xb;
    cfg.ba = 1;
    cfg.h8 = 0;
    cfg.w10 = PartyMenu_RefreshItemLearningPreview;
    cfg.w14 = PartyMenu_ClearItemNameLabel;
    cfg.w18 = PartyMenu_UpdateItemLearningHelp;
    cfg.w2c = PartyMenu_UpdateItemLearningRow;
    self->wa0 = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &hdr);
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 7) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w7c;
        cfg.h4 = 0x11;
        cfg.h6 = 0xb;
        cfg.h8 = 3;
        cfg.w10 = PartyMenu_PrepareBankedItemListWindow;
        cfg.w18 = PartyMenu_UpdateBankedItemSelectionPreview;
        cfg.w2c = PartyMenu_UpdateBankedItemRow;
        cfg.w1c = PartyMenu_ProcessBankedItemSelection;
        cfg.w28 = PartyMenu_ProcessBankedItemConfirmation;
        self->wa4 = UiObj_Create(0, 0x220, PartyMenu_HandleBankedListMessage, &hdr);
        a = self->wa4;
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w7c;
        cfg.h4 = 0x13;
        cfg.h6 = 0xffff;
        cfg.h8 = 4;
        cfg.w10 = PartyMenu_InitializeBankedItemHelpPanel;
        cfg.w14 = PartyMenu_ReleaseBankedPanelResources;
        self->wac = UiObj_Create(0, 0x220, PartyMenu_HandleBankedPanelMessage, &hdr);
        b = self->wac;
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w7c;
        cfg.h4 = 0x10;
        cfg.h6 = 0xffff;
        cfg.h8 = 2;
        cfg.w10 = PartyMenu_InitializeBankTabsPanel;
        cfg.w14 = PartyMenu_ClearBankTabLabel;
        cfg.bb = 1;
        c = UiObj_Create(0, 0x220, PartyMenu_HandleBankedPanelMessage, &hdr);
        self->wa8 = c;
        a->w1cc = b;
        a->w1d0 = c;
        b->w1d4 = a;
        c->w1d4 = a;
    }
    if (PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 2;
        cfg.h6 = 0xb;
        cfg.ba = 1;
        cfg.w10 = PartyMenu_PrepareAbilityCategoryWindow;
        cfg.w18 = PartyMenu_UpdateAbilityCategoryAndHelp;
        cfg.w2c = PartyMenu_UpdateAbilityCategoryRow;
        cfg.h8 = 0;
        cfg.w1c = PartyMenu_ProcessAbilityCategorySelection;
        cfg.w20 = PartyMenu_BuildAbilityCategoryRows;
        cfg.w24 = PartyMenu_ProcessAbilityCategoryClearRequest;
        cfg.w28 = PartyMenu_ProcessAbilityCategoryClearConfirmation;
        self->w8c = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 9;
        cfg.h6 = 0xb;
        cfg.h8 = 0;
        cfg.w10 = PartyMenu_PrepareAbilityListWindow;
        cfg.w14 = PartyMenu_ClearAbilityListLabel;
        cfg.w18 = PartyMenu_UpdateAbilitySlotHelp;
        cfg.w2c = PartyMenu_UpdateAbilityListRow;
        cfg.w1c = PartyMenu_ProcessAbilitySlotSelection;
        cfg.w28 = 0;
        self->wb4 = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 0x12;
        cfg.h6 = 0xc;
        cfg.h8 = 0;
        cfg.w10 = PartyMenu_PrepareAbilityListWindow;
        cfg.w14 = PartyMenu_ClearAbilityListLabel;
        cfg.w18 = PartyMenu_UpdateAbilitySlotHelp;
        cfg.w2c = PartyMenu_UpdateAlternateAbilityListRow;
        cfg.w1c = PartyMenu_ProcessAbilitySlotSelection;
        cfg.w28 = PartyMenu_ProcessAbilitySlotConfirmation;
        self->wbc = UiObj_Create(0, 0x220, PartyMenu_HandlePreviewListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 0x12;
        cfg.h6 = 0xc;
        cfg.h8 = 0;
        cfg.w10 = PartyMenu_BuildAbilityGroupRows;
        cfg.w14 = PartyMenu_ClearAbilityGroupLabel;
        cfg.w18 = PartyMenu_UpdateAbilityGroupAndHelp;
        cfg.w2c = PartyMenu_UpdateAbilityGroupRow;
        cfg.w1c = PartyMenu_ApplyAbilityGroupSelection;
        self->wb8 = UiObj_Create(0, 0x220, PartyMenu_HandleAbilityGroupListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 0xe;
        cfg.h6 = 0xb;
        cfg.ba = 1;
        cfg.h8 = 0;
        cfg.w10 = PartyMenu_InitializeUnitFlagListWindow;
        cfg.w18 = PartyMenu_UpdateUnitFlagSelectionHelp;
        cfg.w2c = PartyMenu_UpdateUnitFlagRow;
        cfg.w20 = PartyMenu_BuildUnitFlagRows;
        self->w90 = UiObj_Create(0, 0x220, PartyMenu_HandleListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        MI_CpuFill8(&cfg, 0, 0x30);
        cfg.w0 = (u32)self;
        cfg.wc = self->w78;
        cfg.h4 = 0xb;
        cfg.h6 = 0xb;
        cfg.h8 = 0;
        cfg.ba = 1;
        cfg.w10 = PartyMenu_InitializeUnitTypeListWindow;
        cfg.w18 = PartyMenu_UpdateComparisonStatsAndHelp;
        cfg.w2c = PartyMenu_UpdateUnitTypeRow;
        cfg.w1c = PartyMenu_ProcessUnitTypeSelection;
        cfg.w20 = PartyMenu_BuildUnitTypeRows;
        self->w9c = UiObj_Create(0, 0x220, PartyMenu_HandleUnitTypeListMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() != 3 && PartyMenu_GetEntryMode() != 6 && PartyMenu_GetEntryMode() != 5 && PartyMenu_GetEntryMode() != 7) {
        self->w94 = UiObj_Create(0, 0x98, PartyMenu_HandleUnitRecordActionMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
        self->w98 = UiObj_Create(0, 0x5a4, PartyMenu_HandleUnitSortAndReorderMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 5) {
        self->wc0 = UiObj_Create(0, 0xa0, PartyMenu_HandleEquipmentMessage, &hdr);
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 7) {
        return;
    }
    self->wc4 = UiObj_Create(0, 0x8c, PartyMenu_HandleUnitEntryOverlayMessage, &hdr);
}
