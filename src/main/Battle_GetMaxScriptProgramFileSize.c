#include "types.h"
extern u32 gBattleScriptProgramPathTable[];
extern void File_OpenForRead(u32 a, s32 *b, s32 c);
extern void FileEntry_Close(void);
s32 Battle_GetMaxScriptProgramFileSize(s32 a)
{
    u32 i;
    s32 m;
    u32 *p;
    s32 v;
    m = 0;
    i = m;
    p = gBattleScriptProgramPathTable;
    goto cond;
body:
    File_OpenForRead(*p, &v, a);
    FileEntry_Close();
    i++;
    if (m < v) m = v;
    p++;
cond:
    if (i < 3) goto body;
    return m;
}
