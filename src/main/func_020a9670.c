#include "types.h"
extern struct { u32 pad[3]; u32 fc; } data_02130174;
extern void func_020a934c(void);
void func_020a9670(void)
{
    data_02130174.fc = 1;
    func_020a934c();
}
