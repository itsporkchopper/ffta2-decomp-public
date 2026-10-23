#include "types.h"

extern s32 data_02131690[2][2];
extern s32 data_02131644[];
extern void func_020a4b40(void);
extern void func_020b1fdc(s32 p);
extern void func_020e0f6c(void);

void func_020dff30(void)
{
    s32 i, j, z;

    func_020a4b40();
    i = z = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    if (data_02131690[i][j] != 0) {
        func_020b1fdc(data_02131690[i][j]);
        data_02131690[i][j] = z;
    }
    j++;
c2:
    if (j < 2) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    if (data_02131644[9] != 0) func_020b1fdc(data_02131644[9]);
    if (data_02131644[8] != 0) func_020b1fdc(data_02131644[8]);
    if (data_02131644[7] != 0) func_020b1fdc(data_02131644[7]);
    if (data_02131644[6] != 0) func_020b1fdc(data_02131644[6]);
    func_020e0f6c();
}
