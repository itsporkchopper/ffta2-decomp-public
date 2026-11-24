#include "types.h"
#pragma opt_propagation off
typedef struct { char a, b; } P2;
typedef struct { P2 p[12]; } S24;
typedef struct { char c[15]; } S15;
typedef struct { P2 p[10]; } S20;
typedef struct { P2 p[15]; } S30;
extern const char data_0211c140[], data_0211c158[], data_0211c168[], data_0211c174[], data_0211c188[];
extern const char data_0211c194[], data_0211c1a4[], data_0211c1b0[], data_0211c1d4[], data_0211c1f8[];
extern const char data_0211c218[], data_0211c230[];
extern void sprintf(char *d, const char *f, u32 a);
extern void strcat(char *d, const char *s);
extern u32 func_0201d65c(void);
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 FileEntry_Open(char *s);
extern u32 FileEntry_GetSize(u32 a);
extern void FileEntry_Close(u32 a);
u32 Efx_GetResourceFileSize(u32 k, u32 arg)
{
    char b[256];
    char a[256];
    u32 r5, r4;
    switch (k) {
    case 0:
        { S24 *dst = (S24 *)b; const S24 *src = (const S24 *)data_0211c140; *dst = *src; }
        break;
    case 1:
        *(S15 *)b = *(S15 *)data_0211c158;
        sprintf(a, data_0211c168, arg);
        strcat(b, a);
        break;
    case 2:
        { S20 *dst = (S20 *)b; const S20 *src = (const S20 *)data_0211c174; *dst = *src; }
        sprintf(a, data_0211c188, arg);
        strcat(b, a);
        break;
    case 3:
    case 5:
        *(S15 *)b = *(S15 *)data_0211c194;
        sprintf(a, data_0211c1a4, arg);
        strcat(b, a);
        break;
    case 4:
        OS_SPrintf(b, data_0211c1b0, func_0201d65c());
        break;
    case 6:
        OS_SPrintf(b, data_0211c1d4, func_0201d65c());
        break;
    case 7:
        { S30 *dst = (S30 *)b; const S30 *src = (const S30 *)data_0211c1f8; *dst = *src; }
        break;
    case 8:
        OS_SPrintf(b, data_0211c218, func_0201d65c());
        sprintf(a, data_0211c230, arg);
        strcat(b, a);
        break;
    }
    r5 = FileEntry_Open(b);
    r4 = FileEntry_GetSize(r5);
    FileEntry_Close(r5);
    return r4;
}
