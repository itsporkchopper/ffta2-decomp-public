#include "types.h"
extern struct { u32 pad[3]; u32 fc; } data_02130174;
extern void func_020a968c(void);
extern void func_020a8564(void);
void func_020a978c(void)
{
    data_02130174.fc = 0;
    func_020a968c();
    func_020a8564();
}
