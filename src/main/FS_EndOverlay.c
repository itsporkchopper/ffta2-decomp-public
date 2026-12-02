#include "types.h"

typedef struct FsDestructorNode {
    struct FsDestructorNode *next;
    void (*fn)(u32);
    u32 arg;
} FsDestructorNode;

typedef struct {
    u8 pad0[4];
    u32 ramAddress;
    u32 imageSize;
    u32 bssSize;
} FsOverlayInfo;

typedef struct {
    FsDestructorNode *head;
} FsDestructorChain;

extern FsDestructorChain gMslDestructorChain;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

void FS_EndOverlay(FsOverlayInfo *overlayInfo)
{
    for (;;) {
        FsDestructorNode *r4 = 0;
        FsDestructorNode *r5 = 0;
        u32 rangeStart = overlayInfo->ramAddress;
        u32 rangeEnd = rangeStart + (overlayInfo->imageSize + overlayInfo->bssSize);
        u32 irq = OS_DisableInterrupts();
        FsDestructorNode *previousKept = 0;
        FsDestructorNode *chainHead = gMslDestructorChain.head;
        FsDestructorNode *node = chainHead;

        while (node != 0) {
            FsDestructorNode *nextNode;
            u32 nodeArg;
            u32 nodeFn;
            nodeArg = node->arg;
            nextNode = node->next;
            nodeFn = (u32)node->fn;
            if ((nodeArg == 0 && nodeFn >= rangeStart && nodeFn < rangeEnd) || (nodeArg >= rangeStart && nodeArg < rangeEnd)) {
                if (r5 != 0) {
                    r5->next = node;
                } else {
                    r4 = node;
                }
                if (chainHead == node) {
                    gMslDestructorChain.head = nextNode;
                    chainHead = nextNode;
                }
                node->next = 0;
                r5 = node;
                if (previousKept != 0) {
                    previousKept->next = nextNode;
                }
            } else {
                previousKept = node;
            }
            node = nextNode;
        }
        OS_RestoreInterrupts(irq);
        if (r4 == 0) {
            return;
        }
        do {
            void (*fn)(u32) = r4->fn;
            r5 = r4->next;
            if (fn != 0) {
                fn(r4->arg);
            }
            r4 = r5;
        } while (r5 != 0);
    }
}
