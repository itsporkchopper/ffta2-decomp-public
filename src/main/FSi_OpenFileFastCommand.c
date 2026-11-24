#include "types.h"
typedef struct { u8 pad[0x2c]; u32 fatOffset; u32 fatSize; } P;
typedef struct { P *archive; u32 pos; } X;
typedef struct { u32 top; u32 bottom; } B;
typedef struct { u8 pad0[8]; P *archive; u8 pad[0x24]; u32 requestedTop; u32 w34; u32 requestedFileId; } F;
extern s32 FSi_ReadTable(X *, void *, u32);
extern s32 FSi_TranslateCommand(F *, u32);
s32 FSi_OpenFileFastCommand(F *file) {
    B fatEntry;
    X tableCursor;
    P *archive = file->archive;
    u32 fileId = file->w34;
    s32 result;
    u32 fatEntryOffset = fileId << 3;
    if (fatEntryOffset >= archive->fatSize) return 1;
    {
        tableCursor.archive = archive;
        tableCursor.pos = archive->fatOffset + fatEntryOffset;
        result = FSi_ReadTable(&tableCursor, &fatEntry, 8);
        if (result != 0) return result;
        file->requestedTop = fatEntry.top;
        file->w34 = fatEntry.bottom;
        file->requestedFileId = fileId;
        return FSi_TranslateCommand(file, 7);
    }
    return 1;
}
