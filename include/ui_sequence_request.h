#ifndef UI_SEQUENCE_REQUEST_H
#define UI_SEQUENCE_REQUEST_H

#include "types.h"

struct UiSequenceObjectPrefix;

typedef struct UiSequenceCreationArguments {
    u32 inlineCreationParameters;
    u32 requestCreationData;
    struct UiSequenceObjectPrefix *sequenceOwner;
} UiSequenceCreationArguments;

typedef u32 (*UiSequenceRequestConstructor)(UiSequenceCreationArguments *arguments);

u32 UiWindow_CreateAndOpenChoiceRequest(UiSequenceCreationArguments *arguments);
u32 UiWindow_CreateAndOpenMessageRequest(UiSequenceCreationArguments *arguments);

typedef struct { UiSequenceRequestConstructor createRequestCallbacks[3]; } UiChildRequestConstructorTable;
extern const UiChildRequestConstructorTable gUiWindowChildRequestConstructors;

#endif
