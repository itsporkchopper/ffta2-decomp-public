#include "types.h"

typedef struct TextLineNode {
    struct TextLineNode *next;
    u8 pad[0xc];
    u8 drawParameters[0x1c];
    u8 alpha;
} TextLineNode;

typedef struct {
    TextLineNode *head;
} TextLineListHead;

typedef struct {
    u8 pad[8];
    TextLineListHead *lineList;
} TextLineDrawTask;

extern void Text_DrawLine(void *drawParameters);

void Text_DrawLineListTask(TextLineDrawTask *task)
{
    TextLineNode *node = task->lineList->head;
    goto cond;
body:
    if (node->alpha > 1) {
        Text_DrawLine(node->drawParameters);
    }
    node = node->next;
cond:
    if (node != 0) goto body;
}
