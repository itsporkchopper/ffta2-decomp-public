#include "types.h"

extern void GraphicsTransferQueue_FreeDeferredSources(void);

void GraphicsTransferQueue_FreeDeferredSourcesTask(void) {
    GraphicsTransferQueue_FreeDeferredSources();
}
