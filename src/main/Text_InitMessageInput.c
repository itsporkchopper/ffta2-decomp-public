#include "types.h"

typedef struct TextMessageInput {
    u8 pad0[0x150]; u8 f150; u8 pad3[0xb]; u8 f15c_0 : 1;
} TextMessageInput;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Msg_GetString(void *messageId, void *textAddressOut, void *out2);

void Text_InitMessageInput(void *messageId, TextMessageInput *input)
{
    MI_CpuFill8(input, 0, 0x160);
    input->f15c_0 = 1;
    input->f150 = 0x1f;
    *(u16 *)((u8 *)input + 0x152) = 0x7fff;
    Msg_GetString(messageId, (u8 *)input + 0xc, (u8 *)input + 0x148);
}
