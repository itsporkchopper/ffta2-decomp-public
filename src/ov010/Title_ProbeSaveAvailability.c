#include "types.h"

extern void func_02113fac(void);
extern void func_02113fc0(void);
extern void func_0210cf14(void);
extern void func_0210da34(void *a);
extern s32 Title_CheckLinkedSavePayloads(void *a, void *b);
extern s32 Title_CheckSaveDirectoryAvailability(void *a, void *b);

void Title_ProbeSaveAvailability(void *a, u32 *b, u32 *c)
{
    u32 buf;

    func_02113fac();
    *b = 0;
    *c = 0;
    func_0210cf14();
    if (Title_CheckLinkedSavePayloads(a, &buf) == 0) {
        *b = 1;
        func_0210cf14();
    }
    if (Title_CheckSaveDirectoryAvailability(a, &buf) == 0) {
        *c = 1;
    }
    func_0210da34(&buf);
    func_02113fc0();
}
