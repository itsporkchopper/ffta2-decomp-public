#include "event_message_task.h"

// linker-alias: gEventScriptInputFadeOutTask gEventMessageTaskState 0x4 .bss
// linker-alias: gEventMessageSegmentedTextPanelTask gEventMessageTaskState 0x8 .bss
// linker-alias: gEventMessageSharedUnitMessageTask gEventMessageTaskState 0xc .bss
// linker-alias: gEventScriptChoiceFaceTexture gEventMessageTaskState 0x10 .bss
// linker-alias: gEventScriptInputFadeOutResourceCleanupSuppressed gEventMessageTaskState 0x14 .bss

EventMessageTaskState gEventMessageTaskState;
