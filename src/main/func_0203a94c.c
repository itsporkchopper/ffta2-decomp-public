#include "types.h"
extern void func_0203a838(void *, const char *, char *);
void func_0203a94c(void *o, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    func_0203a838(o, fmt, (char *)&ap);
}
