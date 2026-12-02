#include "item_icon_load_slots.h"
#include "file_entry_slot.h"
typedef struct {
    u8 pad[0x10];
    void *data;
} ItemIconResourceLoad;

extern u8 *gItemIconBankHeaders[];
extern char gItemIconPakAllocPathFmt[];
extern char gItemIconPakReadPathFmt[];
extern char gItemIconPakReadOnePathFmt[];
extern char gItemIconPalettePath[];

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern ItemIconResourceLoad *UiResource_LoadFileByMode(void *name, u32 heapId, u32 mode);
extern void *FileEntry_Open(void *buf);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void FileEntry_StartRead(void *entry, u32 destinationAddress, u32 byteCount);
extern void FileEntry_StartReadRange(void *entry, u32 destinationAddress, u32 off, u32 n);
extern s32 FileEntry_IsDone(void *entry);
extern void FileEntry_Close(void *slot);
extern void Mem_Free(void *ptr);
extern s32 ItemIcon_GetBankIndex(u32 itemId);

void ItemIcon_StartBankLoad(u32 slotIndex, u32 heapId)
{
    u8 buf[0x40];
    ItemIconLoadSlot *slot = &gItemIconLoadSlots[slotIndex];
    ItemIconResourceLoad *resourceLoad;
    void *loadedData;
    if (slot->fileHandle != 0 || slot->data != 0) return;
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakAllocPathFmt, slotIndex);
    resourceLoad = UiResource_LoadFileByMode(buf, heapId, 1);
    slot->fileHandle = resourceLoad;
    loadedData = resourceLoad->data;
    slot->data = loadedData;
    slot->bankHeader = gItemIconBankHeaders[slotIndex];
    slot->flags = 1;
}

void ItemIcon_StartBankRead(u32 slotIndex, u32 destinationAddress)
{
    u8 buf[0x40];
    ItemIconLoadSlot *slot = &gItemIconLoadSlots[slotIndex];
    if (slot->fileHandle != 0 || slot->data != 0) return;
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakReadPathFmt, slotIndex);
    slot->fileHandle = FileEntry_Open(buf);
    FileEntry_StartRead(slot->fileHandle, destinationAddress, FileEntry_GetSize(slot->fileHandle));
    slot->data = (u8 *)destinationAddress;
    slot->bankHeader = gItemIconBankHeaders[slotIndex];
    slot->flags = 0;
}

void ItemIcon_UnloadSlot(u32 slotIndex)
{
    ItemIconLoadSlot *slot;
    slot = &gItemIconLoadSlots[slotIndex];
    if (slot->fileHandle != 0) {
        FileEntry_Close(slot->fileHandle);
        slot->fileHandle = 0;
    }
    if (slot->flags & 1) {
        if (slot->data != 0) {
            Mem_Free(slot->data);
            slot->data = 0;
        }
    } else {
        if (slot->data != 0) {
            slot->data = 0;
        }
    }
    slot->flags = 0;
    slot->bankHeader = 0;
}

#pragma opt_propagation off
u32 ItemIcon_StartTextureRead(u32 destinationAddress, u32 itemId)
{
    u8 buf[0x40];
    ItemIconLoadSlot *textureReadSlot = &gItemIconTextureReadSlot;
    s32 idx;
    s32 t;
    if (textureReadSlot->fileHandle != 0) return 0;
    idx = ItemIcon_GetBankIndex(itemId);
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakReadOnePathFmt, idx);
    textureReadSlot->fileHandle = FileEntry_Open(buf);
    goto cond;
body:
    itemId = (u16)(itemId - 0x100);
cond:
    if (itemId >= 0x100) goto body;
    t = (gItemIconBankHeaders[idx] + ((s32)itemId >> 1))[4];
    if (itemId & 1) idx = (t >> 4) & 3;
    else idx = t & 3;
    FileEntry_StartReadRange(textureReadSlot->fileHandle, destinationAddress, itemId << 7, 0x80);
    return idx;
}
#pragma opt_propagation reset

void ItemIcon_StartPaletteLoad(u32 heapId)
{
    ItemIconLoadSlot *slot = &gItemIconPaletteLoadSlot;
    ItemIconResourceLoad *resourceLoad;
    if (slot->fileHandle != 0 || slot->data != 0) return;
    resourceLoad = UiResource_LoadFileByMode(gItemIconPalettePath, heapId, 1);
    slot->fileHandle = resourceLoad;
    slot->data = resourceLoad->data;
    slot->flags = 1;
}

s32 ItemIcon_PollLoads(void)
{
    ItemIconLoadSlot *slots;
    s32 i;
    u32 z;
    i = 0;
    slots = gItemIconLoadSlots;
    z = i;
    goto cond;
body:
    if (slots[i].fileHandle != 0) {
        if (FileEntry_IsDone(slots[i].fileHandle) != 0) {
            FileEntry_Close(slots[i].fileHandle);
            slots[i].fileHandle = (void *)z;
        } else {
            return 0;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
    return 1;
}

u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *dst, u32 itemId)
{
    ItemIconLoadSlot *slot;
    u8 r;
    u8 *bankHeader;
    u8 *slotData;
    s32 t;
    slot = &gItemIconLoadSlots[ItemIcon_GetBankIndex(itemId)];
    r = 0;
    if (slot->fileHandle != 0) return r;
    bankHeader = slot->bankHeader;
    if (bankHeader != 0 && (slotData = slot->data) != 0) {
        goto cond;
body:
        itemId = (u16)(itemId - 0x100);
cond:
        if (itemId >= 0x100) goto body;
        t = (bankHeader + ((s32)itemId >> 1))[4];
        if (itemId & 1) t = t >> 4;
        r = t & 3;
        if (dst != 0) MI_CpuCopy8(slotData + (itemId << 7), dst, 0x80);
    }
    return r;
}

void *ItemIcon_GetPaletteData(void)
{
    return gItemIconLoadSlots[3].data;
}
