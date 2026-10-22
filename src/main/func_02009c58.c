#include "types.h"
extern void func_02009d74(u32, u32, u32, u32, u32);
void func_02009c58(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j) {
    func_02009d74(0xe, a | (i << 16), c, f | ((g << 24) | (h << 22)), e | (((d << 26) | (b << 24)) | (j << 16)));
}
