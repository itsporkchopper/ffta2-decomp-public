#include "save_data.h"

extern SaveMetadata *SaveData_GetMetadata(void);
extern u8 *Text_GetPrimaryArgument(void);
extern u8 *Text_GetSecondaryArgument(void);
extern u8 *Text_ResolveUnitName(s32 a);
extern u8 *Text_FormatValueToScratch(u8 *value);
extern u8 *Msg_GetString(u32 messageId, s32 textAddressOut, s32 out2);
extern void Text_FormatValueToBuffer(void *valueAddress, void *destinationAddress);
extern void Text_ExpandSubstitutions(void *destination, void *source);
extern u8 gTextSubstitutionToken18MessageId[], gTextSubstitutionToken4MessageId[], gTextSubstitutionToken6MessageId[], gTextSubstitutionToken8MessageId[], gTextSubstitutionToken10MessageId[];
extern u8 gTextSubstitutionToken41MessageId[], gTextSubstitutionToken43MessageId[], gTextSubstitutionToken17MessageId[], gTextSubstitutionToken36MessageId[];
extern u8 gTextSubstitutionToken13MessageId[], gTextSubstitutionToken15MessageId[];
extern u8 gTextSubstitutionToken5Value[], gTextSubstitutionToken7Value[], gTextSubstitutionToken9Value[], gTextSubstitutionToken11Value[], gTextSubstitutionToken42Value[];
extern u8 gTextSubstitutionToken44Value[], gTextEntryDetailSubstitutionValue[], gTextSubstitutionToken37Value[], gAuctionChargeAmountArgument[], gTextSubstitutionToken16Value[], gAuctionTextToken27Value[];
extern u8 gAuctionTextToken28Value[], gTextSubstitutionToken28OutputBuffer[], gAuctionThresholdLabelMessageId[], gAuctionProgressEventMessageId[], gTextSubstitutionOutputBuffer[];

u8 *Text_ResolveSubstitution(u32 substitutionId, s32 arg)
{
    switch (substitutionId) {
    default:
        return SaveData_GetMetadata()->nameEntryModeZeroText;
    case 0:
        return SaveData_GetMetadata()->nameEntryModeZeroText;
    case 1:
        return SaveData_GetMetadata()->nameEntryModeOneText;
    case 2:
        return Text_ResolveUnitName(1);
    case 3:
        return Text_ResolveUnitName(0);
    case 18:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken18MessageId, 0, arg);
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
        return Msg_GetString(*(u16 *)gTextSubstitutionToken4MessageId, 0, arg);
    case 5:
        Text_FormatValueToBuffer(gTextSubstitutionToken5Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 6:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken6MessageId, 0, arg);
    case 7:
        Text_FormatValueToBuffer(gTextSubstitutionToken7Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 8:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken8MessageId, 0, arg);
    case 9:
        Text_FormatValueToBuffer(gTextSubstitutionToken9Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 10:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken10MessageId, 0, arg);
    case 11:
        Text_FormatValueToBuffer(gTextSubstitutionToken11Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 41:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken41MessageId, 0, arg);
    case 42:
        Text_FormatValueToBuffer(gTextSubstitutionToken42Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 43:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken43MessageId, 0, arg);
    case 44:
        Text_FormatValueToBuffer(gTextSubstitutionToken44Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 12:
        Text_FormatValueToBuffer(gTextEntryDetailSubstitutionValue, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 37:
        Text_FormatValueToBuffer(gTextSubstitutionToken37Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 17:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken17MessageId, 0, arg);
    case 36:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken36MessageId, 0, arg);
    case 13:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken13MessageId, 0, 0);
    case 14:
    case 31:
        Text_FormatValueToBuffer(gAuctionChargeAmountArgument, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 15:
        return Msg_GetString(*(u16 *)gTextSubstitutionToken15MessageId, 0, 0);
    case 16:
        Text_FormatValueToBuffer(gTextSubstitutionToken16Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 27:
        Text_FormatValueToBuffer(gAuctionTextToken27Value, gTextSubstitutionOutputBuffer);
        return gTextSubstitutionOutputBuffer;
    case 28:
        Text_FormatValueToBuffer(gAuctionTextToken28Value, gTextSubstitutionToken28OutputBuffer);
        return gTextSubstitutionToken28OutputBuffer;
    case 32:
        return Msg_GetString((u16)*(u32 *)gAuctionThresholdLabelMessageId, 0, 0);
    case 33:
        Text_ExpandSubstitutions(gTextSubstitutionOutputBuffer, Msg_GetString((u16)*(u32 *)gAuctionProgressEventMessageId, 0, 0));
        return gTextSubstitutionOutputBuffer;
    }
}
