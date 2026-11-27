#include "types.h"

extern u8 *SaveData_GetMetadata(void);
extern u8 *Text_GetPrimaryArgument(void);
extern u8 *Text_GetSecondaryArgument(void);
extern u8 *Text_ResolveUnitName(s32 a);
extern u8 *Text_FormatValueToScratch(u8 *a);
extern u8 *Msg_GetString(u32 a, s32 b, s32 c);
extern void Text_FormatValueToBuffer(void *a, void *b);
extern void Text_ExpandSubstitutions(void *a, void *b);
extern u8 data_02131cbc[], data_02131bb2[], data_02131bb0[], data_02131ba6[], data_02131ba4[];
extern u8 data_02131ba2[], data_02131ba0[], gTextSubstitutionToken17MessageId[], data_02131b84[];
extern u8 data_02131cd6[], data_02131cd4[];
extern u8 data_02131bac[], data_02131ba8[], data_02131b9c[], data_02131b98[], data_02131b94[];
extern u8 data_02131b90[], gTextEntryDetailSubstitutionValue[], data_02131b88[], data_02131cd8[], data_02131cd0[], gAuctionTextToken27Value[];
extern u8 gAuctionTextToken28Value[], data_02131c90[], gAuctionThresholdLabelMessageId[], gAuctionProgressEventMessageId[], data_02131c7c[];

u8 *Text_ResolveSubstitution(u32 id, s32 arg)
{
    switch (id) {
    default:
        return SaveData_GetMetadata() + 0x2c;
    case 0:
        return SaveData_GetMetadata() + 0x2c;
    case 1:
        return SaveData_GetMetadata() + 0x18;
    case 2:
        return Text_ResolveUnitName(1);
    case 3:
        return Text_ResolveUnitName(0);
    case 18:
        return Msg_GetString(*(u16 *)data_02131cbc, 0, arg);
    case 45:
        return Msg_GetString((u16)((s32)Text_GetPrimaryArgument() + 0x2ee0), 0, 0);
    case 19:
    case 25:
    case 29:
        return Text_FormatValueToScratch(Text_GetPrimaryArgument());
    case 20:
    case 21:
    case 22:
    case 23:
        return Msg_GetString((u16)((s32)Text_GetPrimaryArgument() + 0x2af8), 0, arg);
    case 24:
        return Msg_GetString((u16)((s32)Text_GetPrimaryArgument() + 0x3e8), 0, arg);
    case 26:
        return Text_FormatValueToScratch(Text_GetSecondaryArgument());
    case 34:
        return Msg_GetString((u16)((s32)Text_GetPrimaryArgument() + 0xbb8), 0, arg);
    case 35:
        return Msg_GetString((u16)((s32)Text_GetSecondaryArgument() + 0xbb8), 0, arg);
    case 40:
        return Msg_GetString((u16)(s32)Text_GetPrimaryArgument(), 0, arg);
    case 4:
        return Msg_GetString(*(u16 *)data_02131bb2, 0, arg);
    case 5:
        Text_FormatValueToBuffer(data_02131bac, data_02131c7c);
        return data_02131c7c;
    case 6:
        return Msg_GetString(*(u16 *)data_02131bb0, 0, arg);
    case 7:
        Text_FormatValueToBuffer(data_02131ba8, data_02131c7c);
        return data_02131c7c;
    case 8:
        return Msg_GetString(*(u16 *)data_02131ba6, 0, arg);
    case 9:
        Text_FormatValueToBuffer(data_02131b9c, data_02131c7c);
        return data_02131c7c;
    case 10:
        return Msg_GetString(*(u16 *)data_02131ba4, 0, arg);
    case 11:
        Text_FormatValueToBuffer(data_02131b98, data_02131c7c);
        return data_02131c7c;
    case 41:
        return Msg_GetString(*(u16 *)data_02131ba2, 0, arg);
    case 42:
        Text_FormatValueToBuffer(data_02131b94, data_02131c7c);
        return data_02131c7c;
    case 43:
        return Msg_GetString(*(u16 *)data_02131ba0, 0, arg);
    case 44:
        Text_FormatValueToBuffer(data_02131b90, data_02131c7c);
        return data_02131c7c;
    case 12:
        Text_FormatValueToBuffer(gTextEntryDetailSubstitutionValue, data_02131c7c);
        return data_02131c7c;
    case 37:
        Text_FormatValueToBuffer(data_02131b88, data_02131c7c);
        return data_02131c7c;
    case 17:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken17MessageId, 0, arg);
    case 36:
        return Msg_GetString(*(u16 *)data_02131b84, 0, arg);
    case 13:
        return Msg_GetString(*(u16 *)data_02131cd6, 0, 0);
    case 14:
    case 31:
        Text_FormatValueToBuffer(data_02131cd8, data_02131c7c);
        return data_02131c7c;
    case 15:
        return Msg_GetString(*(u16 *)data_02131cd4, 0, 0);
    case 16:
        Text_FormatValueToBuffer(data_02131cd0, data_02131c7c);
        return data_02131c7c;
    case 27:
        Text_FormatValueToBuffer(gAuctionTextToken27Value, data_02131c7c);
        return data_02131c7c;
    case 28:
        Text_FormatValueToBuffer(gAuctionTextToken28Value, data_02131c90);
        return data_02131c90;
    case 32:
        return Msg_GetString((u16)*(u32 *)gAuctionThresholdLabelMessageId, 0, 0);
    case 33:
        Text_ExpandSubstitutions(data_02131c7c, Msg_GetString((u16)*(u32 *)gAuctionProgressEventMessageId, 0, 0));
        return data_02131c7c;
    }
}
