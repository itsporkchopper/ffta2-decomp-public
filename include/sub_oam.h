#ifndef FFTA2_SUB_OAM_H
#define FFTA2_SUB_OAM_H

#include "assert_size.h"
#include "types.h"

typedef struct SubOamEntry {
    u32 packedAttributes01;
    u16 attribute2;
    /* Each group of four entries stores PA, PB, PC and PD in order. */
    s16 affineParameter;
} SubOamEntry;
SYSTEM_DATA_ASSERT_SIZE(SubOamEntry, 8);

SubOamEntry *SubOam_GetBuffer(void);
void MenuGraphics_AppendSubOamEntry(SubOamEntry *oamEntry);

#endif
