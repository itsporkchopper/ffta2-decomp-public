#include "menu_graphics_scene_task.h"

extern u16 Scene_GetCurrentId(void);

extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_ClearSceneTaskTextObjects(void);
extern void MenuGraphics_ReleaseSubTilemapSceneResources(void);
extern void ItemInfo_StopUnitView(void);
extern void *gMenuGraphicsControl;
extern const char gMenuNcRomIndexPathFmt[];
extern void Mem_Free(void *);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *, const char *, s32);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, void *, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern s32 MenuGraphics_ResolveSceneIndex(s32);
extern void MenuGraphics_ReleaseSubScreenBgAndObjResources(void);

void MenuGraphics_InitializeSceneTaskTables(void)
{
    s32 sceneTaskIndex;
    s32 defaultDescriptorIndex;
    MI_CpuFill8(gMenuGraphicsSceneTaskDescriptors, 0, 0xa0);
    gMenuGraphicsSceneTaskDescriptors[3].heapId = 3;
    gMenuGraphicsSceneTaskDescriptors[3].entryPoint = MenuGraphics_RunSubScreenMenuTask;
    gMenuGraphicsSceneTaskDescriptors[3].release = MenuGraphics_ClearSceneTaskTextObjects;
    gMenuGraphicsSceneTaskDescriptors[3].stackByteCount = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[3].taskId = 0xaf;
    gMenuGraphicsSceneTaskDescriptors[1].heapId = 3;
    gMenuGraphicsSceneTaskDescriptors[1].entryPoint = MenuGraphics_RunSubTilemapSceneTask;
    gMenuGraphicsSceneTaskDescriptors[1].release = MenuGraphics_ReleaseSubTilemapSceneResources;
    gMenuGraphicsSceneTaskDescriptors[1].stackByteCount = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[1].taskId = 0xbc;
    gMenuGraphicsSceneTaskDescriptors[7].heapId = 3;
    gMenuGraphicsSceneTaskDescriptors[7].entryPoint = ItemInfo_RunUnitViewTask;
    gMenuGraphicsSceneTaskDescriptors[7].release = ItemInfo_StopUnitView;
    gMenuGraphicsSceneTaskDescriptors[7].stackByteCount = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[7].taskId = 0xbc;
    defaultDescriptorIndex = sceneTaskIndex = 0;
    goto cond;
body:
    gMenuGraphicsSceneTaskDescriptorIndices[sceneTaskIndex] = defaultDescriptorIndex;
    sceneTaskIndex++;
cond:
    if (sceneTaskIndex < 0x15) goto body;
    gMenuGraphicsSceneTaskDescriptorIndices[3] = 7;
    gMenuGraphicsSceneTaskDescriptorIndices[4] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[5] = 5;
    gMenuGraphicsSceneTaskDescriptorIndices[6] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0xb] = 1;
    gMenuGraphicsSceneTaskDescriptorIndices[0xd] = 4;
    gMenuGraphicsSceneTaskDescriptorIndices[0xe] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0xf] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0x10] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0x11] = 3;
}

#pragma push
#pragma opt_propagation off


void MenuGraphics_StartSceneTaskAndClearRestartGate(void)
{
    s32 sceneTaskDescriptorIndex = gMenuGraphicsSceneTaskDescriptorIndices[gMenuGraphicsSceneTaskIndex];
    MenuGraphicsSceneTaskDescriptor *descriptor = &gMenuGraphicsSceneTaskDescriptors[sceneTaskDescriptorIndex];
    if (descriptor->entryPoint != 0) {
        gMenuGraphicsSceneTaskHandle = Task_Create(descriptor->heapId, (u32)descriptor->entryPoint, descriptor->stackByteCount, descriptor->taskId);
    }
    gMenuGraphicsSceneTaskRestartPending = 0;
}
#pragma pop

void MenuGraphics_LoadLocalizedIndex(MenuGraphicsTaskYieldContextPrefix *task)
{
    char localizedIndexPath[0x40];
    s32 fileEntryAddress;
    s32 fileSizeBytes;
    if (gMenuGraphicsControl != 0) {
        Mem_Free(gMenuGraphicsControl);
    }
    OS_SPrintf(localizedIndexPath, gMenuNcRomIndexPathFmt, Language_GetResourceCode());
    fileEntryAddress = FileEntry_Open(localizedIndexPath);
    fileSizeBytes = FileEntry_GetSize(fileEntryAddress);
    gMenuGraphicsControl = Mem_AllocFromHeap(0, fileSizeBytes, 6, 0);
    FileEntry_StartRead(fileEntryAddress, gMenuGraphicsControl, fileSizeBytes);
    goto cond;
body:
    task->yieldToScheduler(1);
cond:
    if (FileEntry_IsDone(fileEntryAddress) == 0) goto body;
    FileEntry_Close(fileEntryAddress);
}

void MenuGraphics_RunSceneTaskDispatcher(MenuGraphicsTaskYieldContextPrefix *task)
{
    gMenuGraphicsSceneTaskIndex = 0;
    gMenuGraphicsSceneTaskHandle = 0;
    gMenuGraphicsSceneTaskRestartPending = 0;
    MenuGraphics_LoadLocalizedIndex(task);
    MenuGraphics_InitializeSceneTaskTables();
    for (;;) {
        if (gMenuGraphicsSceneTaskRestartPending != 0) {
            if (gMenuGraphicsSceneTaskIndex == MenuGraphics_ResolveSceneIndex(Scene_GetCurrentId())) {
                MenuGraphics_StartSceneTaskAndClearRestartGate();
            }
        }
        task->yieldToScheduler(1);
    }
}

void MenuGraphics_PrepareSceneTaskChange(s32 sceneId)
{
    s32 currentSceneTaskIndex = gMenuGraphicsSceneTaskIndex;
    s32 nextSceneTaskIndex = MenuGraphics_ResolveSceneIndex(sceneId);
    s32 sceneTaskDescriptorIndex = gMenuGraphicsSceneTaskDescriptorIndices[currentSceneTaskIndex];
    MenuGraphicsSceneTaskDescriptor *descriptor = &gMenuGraphicsSceneTaskDescriptors[sceneTaskDescriptorIndex];
    s32 nextSceneTaskDescriptorIndex = gMenuGraphicsSceneTaskDescriptorIndices[nextSceneTaskIndex];
    if (gMenuGraphicsSceneTaskHandle != 0) {
        if (descriptor->release != 0) {
            descriptor->release();
        }
        Task_Kill(gMenuGraphicsSceneTaskHandle);
        gMenuGraphicsSceneTaskHandle = 0;
    }
    gMenuGraphicsSceneTaskIndex = nextSceneTaskIndex;
    gMenuGraphicsSceneTaskRestartPending = 1;
    if (currentSceneTaskIndex == 0xd && nextSceneTaskIndex == 6) {
        gMenuGraphicsSceneTaskRestartPending = 0;
    } else if (sceneTaskDescriptorIndex == 3 && nextSceneTaskDescriptorIndex != 3) {
        MenuGraphics_ReleaseSubScreenBgAndObjResources();
    }
    if (currentSceneTaskIndex == 3) {
        if (nextSceneTaskIndex == 0xb || nextSceneTaskIndex == 0x14) {
            gMenuGraphicsSceneTaskRestartPending = 0;
        }
    }
}

void MenuGraphics_StopSceneTask(void)
{
    s32 sceneTaskDescriptorIndex = gMenuGraphicsSceneTaskDescriptorIndices[gMenuGraphicsSceneTaskIndex];
    MenuGraphicsSceneTaskDescriptor *descriptor = &gMenuGraphicsSceneTaskDescriptors[sceneTaskDescriptorIndex];
    if (gMenuGraphicsSceneTaskHandle != 0) {
        if (descriptor->release != 0) {
            descriptor->release();
        }
        Task_Kill(gMenuGraphicsSceneTaskHandle);
        gMenuGraphicsSceneTaskHandle = 0;
    }
    if (sceneTaskDescriptorIndex == 3) {
        MenuGraphics_ReleaseSubScreenBgAndObjResources();
    }
}

#pragma push
#pragma opt_propagation off


void MenuGraphics_StartSceneTask(void)
{
    s32 sceneTaskDescriptorIndex = gMenuGraphicsSceneTaskDescriptorIndices[gMenuGraphicsSceneTaskIndex];
    MenuGraphicsSceneTaskDescriptor *descriptor = &gMenuGraphicsSceneTaskDescriptors[sceneTaskDescriptorIndex];
    if (descriptor->entryPoint != 0) {
        gMenuGraphicsSceneTaskHandle = Task_Create(descriptor->heapId, (u32)descriptor->entryPoint, descriptor->stackByteCount, descriptor->taskId);
    }
}
#pragma pop

void MenuGraphics_SetSceneTaskIndex(u32 sceneTaskIndex)
{
    gMenuGraphicsSceneTaskIndex = sceneTaskIndex;
}

u32 MenuGraphics_GetSceneTaskIndex(void)
{
    return gMenuGraphicsSceneTaskIndex;
}
