#include "types.h"
typedef struct { u32 f0; void *list; void *cur; } G;
extern G data_021299e8;
extern void func_02053188(void);
extern void Mem_FreeThunk(void *p);
void func_0205329c(void)
{
    if (data_021299e8.list != 0) {
        func_02053188();
        Mem_FreeThunk(data_021299e8.list);
        data_021299e8.list = 0;
    }
    if (data_021299e8.cur != 0) data_021299e8.cur = 0;
}
