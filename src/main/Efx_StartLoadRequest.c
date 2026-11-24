#include "types.h"
#pragma opt_propagation off
typedef struct { u32 a, b, c, d; } E;
typedef struct { char c[15]; } S15;
typedef struct { char a, b; } P2;
typedef struct { P2 p[10]; } S20;
extern E data_021298dc[];
extern const char data_0211c23c[], data_0211c24c[], data_0211c258[], data_0211c26c[];
extern const char data_0211c278[], data_0211c288[], data_0211c294[], data_0211c2ac[];
extern void sprintf(char *d, const char *f, u32 a);
extern void strcat(char *d, const char *s);
extern u32 func_0201d65c(void);
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 FileEntry_Open(char *s);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
extern u32 Mem_AllocSigned(u32 a, u32 b);
BOOL Efx_StartLoadRequest(u32 k, u32 arg, u32 x, u32 idx)
{
    char b[256];
    char a[256];
    E *e = &data_021298dc[idx];
    e->b = x;
    e->c = Mem_AllocSigned(5, x);
    switch (k) {
    case 1:
        *(S15 *)b = *(S15 *)data_0211c23c;
        sprintf(a, data_0211c24c, arg);
        strcat(b, a);
        break;
    case 2:
        { S20 *q = (S20 *)b; *q = *(S20 *)data_0211c258; }
        sprintf(a, data_0211c26c, arg);
        strcat(b, a);
        break;
    case 3:
    case 5:
        *(S15 *)b = *(S15 *)data_0211c278;
        sprintf(a, data_0211c288, arg);
        strcat(b, a);
        break;
    case 8:
        OS_SPrintf(b, data_0211c294, func_0201d65c());
        sprintf(a, data_0211c2ac, arg);
        strcat(b, a);
        break;
    case 0: case 4: case 6: case 7:
        break;
    }
    e->d = FileEntry_Open(b);
    FileEntry_StartRead(e->d, e->c, e->b);
    return 1;
}
