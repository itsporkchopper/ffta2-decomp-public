#include "script_vm_native.h"

extern ScriptVmNativeFunction ScriptBuiltin_GetAbsoluteValue;
extern ScriptVmNativeFunction ScriptBuiltin_GetSquareRoot;
extern ScriptVmNativeFunction ScriptBuiltin_WaitFrames;
extern ScriptVmNativeFunction ScriptBuiltin_GetRandomU16;
extern ScriptVmNativeFunction ScriptBuiltin_DiscardArgument;
extern ScriptVmNativeFunction ScriptBuiltin_DiscardTwoArguments;
extern ScriptVmNativeFunction ScriptBuiltin_ReadPadState;
extern ScriptVmNativeFunction ScriptBuiltin_TestAButton;
extern ScriptVmNativeFunction ScriptBuiltin_TestBButton;
extern ScriptVmNativeFunction ScriptBuiltin_IsEventQueueActive;
extern ScriptVmNativeFunction ScriptBuiltin_GetMapDimensions;
extern ScriptVmNativeFunction ScriptBuiltin_RequestProgramFileReplacement;
extern ScriptVmNativeFunction ScriptBuiltin_PlayMenuCue;
extern ScriptVmNativeFunction ScriptBuiltin_PlaySoundEffect;
extern ScriptVmNativeFunction ScriptBuiltin_DiscardFiveArguments;
extern ScriptVmNativeFunction ScriptBuiltin_DiscardFourArgumentsAndReturnZero;
extern ScriptVmNativeFunction ScriptBuiltin_ReadSaveFlag;
extern ScriptVmNativeFunction ScriptBuiltin_WriteSaveFlag;
extern ScriptVmNativeFunction ScriptBuiltin_ReadSavedByte;
extern ScriptVmNativeFunction ScriptBuiltin_WriteSavedByte;
extern ScriptVmNativeFunction ScriptBuiltin_SetFunctionTaskEnabled;
extern ScriptVmNativeFunction ScriptBuiltin_GetUnitEventTemplateProperty;
extern ScriptVmNativeFunction ScriptBuiltin_QuerySecondarySaveBitEight;
extern ScriptVmNativeFunction ScriptBuiltin_SetSecondarySaveBitEight;
extern ScriptVmNativeFunction ScriptBuiltin_DiscardArgumentAndReturnZero;

const ScriptVmNativeEntry gScriptBuiltinTable[] = {
    { 0x1, ScriptBuiltin_GetAbsoluteValue },
    { 0x2, ScriptBuiltin_GetSquareRoot },
    { 0x3, ScriptBuiltin_WaitFrames },
    { 0x4, ScriptBuiltin_GetRandomU16 },
    { 0x5, ScriptBuiltin_DiscardArgument },
    { 0x6, ScriptBuiltin_DiscardTwoArguments },
    { 0x7, ScriptBuiltin_ReadPadState },
    { 0x8, ScriptBuiltin_ReadPadState },
    { 0x9, ScriptBuiltin_ReadPadState },
    { 0xa, ScriptBuiltin_ReadPadState },
    { 0xc, ScriptBuiltin_TestAButton },
    { 0xb, ScriptBuiltin_TestBButton },
    { 0x10, ScriptBuiltin_IsEventQueueActive },
    { 0x20, ScriptBuiltin_GetMapDimensions },
    { 0xd, ScriptBuiltin_RequestProgramFileReplacement },
    { 0xe, ScriptBuiltin_PlayMenuCue },
    { 0xf, ScriptBuiltin_PlaySoundEffect },
    { 0x11, ScriptBuiltin_DiscardFiveArguments },
    { 0x12, ScriptBuiltin_DiscardFourArgumentsAndReturnZero },
    { 0x30, ScriptBuiltin_ReadSaveFlag },
    { 0x31, ScriptBuiltin_WriteSaveFlag },
    { 0x32, ScriptBuiltin_ReadSavedByte },
    { 0x33, ScriptBuiltin_WriteSavedByte },
    { 0x40, ScriptBuiltin_SetFunctionTaskEnabled },
    { 0x41, ScriptBuiltin_GetUnitEventTemplateProperty },
    { 0x42, ScriptBuiltin_QuerySecondarySaveBitEight },
    { 0x43, ScriptBuiltin_SetSecondarySaveBitEight },
    { 0x34, ScriptBuiltin_DiscardArgumentAndReturnZero },
};
