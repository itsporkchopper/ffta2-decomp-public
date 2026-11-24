#include "types.h"
typedef struct Q Q;
typedef struct { u8 pad0[8]; Q *archive; u32 flags; u8 pad10[0x1c]; u32 filePosition; u32 writeSrc; u32 requestedLength; u32 writeLength; } O;
struct Q { u8 pad[0x48]; void (*readFunc)(Q *, u32, u32, u32); void (*writeFunc)(Q *, u32, u32, u32); };
void FSi_WriteFileCommand(O *file) {
    Q *archive = file->archive;
    u32 source = file->writeSrc;
    u32 pos = file->filePosition;
    u32 length = file->writeLength;
    file->filePosition = pos + length;
    archive->writeFunc(archive, source, pos, length);
}
