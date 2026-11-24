# SDK local identifier patch 01

Prepared against `/Users/jocole/misc-repos/ffta2-decomp-naming`, before the additional 60 global symbol renames. 25 functions reviewed, 24 files changed, 166 scoped bindings renamed, 525 identifier-token changes. No source files were edited.

## Artifacts

- `sdk_locals_01.patch`: unified patch using original function-ID filenames.
- `sdk_locals_01_map.tsv`: one row per parameter/local/member/macro-parameter binding; file/function symbol and scope distinguish reused short names.
- `sdk_locals_01_base_hashes.tsv`: SHA-256 of all 25 original source files and proposed results, including the no-op.
- `sdk_locals_01_token_audit.json`: per-function rename counts, independent reconstruction proof and patch SHA-256.

## Evidence and naming decisions

The actual SDK structures and the verified implementation bodies were read before assigning field roles. Sources consulted directly:

- [OSThread / queue and link models](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h).
- [OSContext saved registers](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).
- [OSMessageQueue layout](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/message.h).
- [OSMutex layout](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h).
- [OSAlarm layout](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/alarm.h).
- [Thread lifecycle bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c).
- [Message ring operations](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_message.c).
- [Owned-mutex list operations](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_mutex.c).
- [Alarm setup, insertion and cancellation](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c).

The local structs remain flattened representations. For example, saved context words become contextR0/contextLr/contextCpsr; the original scalar fields representing nested queue heads/tails become joinQueueHead/joinQueueTail and sender/receiver queue components. Alarm 64-bit fields remain the original adjacent u32 fields, named fireLo/fireHi, periodLo/periodHi and startLo/startHi. No types, qualifiers, field order, dimensions, padding or numeric constants change.

The grouped data_0211e9a4 view is not treated as one original SDK struct: matched OS_InitThread (func_02006eec.c) assigns the pointer field at +8 to the current-thread field address, while current-thread accesses use the field at +0x28. Those distinct roles become currentThreadPtr and currentThread respectively; thread.c source confirms the OSi_CurrentThreadPtr and OSi_ThreadInfo.current relationship. The destructor-stack field follows the same matched assignment/use and SDK OSi_StackForDestructor evidence.

Scope-sensitive cases were handled separately:

- func_02007a90 local tail becomes tailMutex, while member T.tail becomes mutexQueueTail.
- func_02007ab4 locals next/prev become nextMutex/prevMutex; the mutex link members next/prev retain their existing names.
- func_02007034 parameter prio and member T.prio both become priority, in separate C namespaces.
- func_020088dc parameter fn and member A.fn both become handler, in separate C namespaces.
- func_020087b0 macro formal a is renamed independently within P, F and S. The macro names, bodies, casts and evaluation order otherwise remain identical.

Known names such as state, id, arg, alarm, now, next and prev are retained where already meaningful. All pad fields and unused storage declarations retain their identifiers. No inline helpers were present in these 25 files.

## Verification

1. patch --dry-run -p1 against the naming worktree succeeds for all 24 patch targets, with no rejects or offsets.
2. An independent unified-diff reader reconstructs every proposed file in memory, checking every original/context line. All 25 original byte hashes and all 25 proposed hashes match the manifest.
3. Independent C token comparison confirms 525 changes, all identifier-token pairs listed in the scoped map. Every other token, whitespace, comment and string is byte-identical. Types, expressions, declaration/field order, control flow and qualifiers consequently retain their original token sequence.
4. Function IDs, external function/data symbol identifiers, typedef/tag names and padding identifiers remain unchanged.
5. No compile or ROM build was run; root will apply this patch before the global-name batch and run function matching plus the gated full-ROM verification.

Patch SHA-256: `075265684e9ea1f9195a1db967a593381b455f6931d286d12e9959f937acb02a`.

## Function inventory

| Original symbol | Verified API | Binding renames | Result |
| --- | --- | ---: | --- |
| func_02007034 | OS_CreateThread | 23 | Identifier-only patch. |
| func_02007130 | OS_ExitThread | 1 | Identifier-only patch. |
| func_02007150 | OSi_ExitThread_ArgSpecified | 5 | Identifier-only patch. |
| func_020071ac | OSi_ExitThread | 5 | Identifier-only patch. |
| func_020071e4 | OSi_ExitThread_Destroy | 4 | Identifier-only patch. |
| func_02007240 | OS_DestroyThread | 5 | Identifier-only patch. |
| func_020072bc | OSi_CancelThreadAlarmForSleep | 2 | Identifier-only patch. |
| func_020073b4 | OS_SelectThread | 2 | Identifier-only patch. |
| func_020073f8 | OS_SetThreadStackWarningOffset | 4 | Identifier-only patch. |
| func_02007414 | OS_SetThreadPriority | 7 | Identifier-only patch. |
| func_020074bc | OS_Sleep | 5 | Identifier-only patch. |
| func_02007564 | OSi_SleepAlarmCallback | 3 | Identifier-only patch. |
| func_02007624 | OS_SetThreadDestructor | 3 | Identifier-only patch. |
| func_02007760 | OS_InitMessageQueue | 11 | Identifier-only patch. |
| func_0200781c | OS_ReceiveMessage | 12 | Identifier-only patch. |
| func_020078c0 | OS_JamMessage | 12 | Identifier-only patch. |
| func_0200795c | OS_InitMutex | 6 | Identifier-only patch. |
| func_02007a54 | OSi_UnlockAllMutex | 7 | Identifier-only patch. |
| func_02007a90 | OSi_EnqueueTail | 5 | Identifier-only patch. |
| func_02007ab4 | OSi_DequeueItem | 6 | Identifier-only patch. |
| func_02008760 | OS_InitAlarm | 0 | No-op: no parameters, locals or eligible declared fields. |
| func_020087a0 | OS_CreateAlarm | 1 | Identifier-only patch. |
| func_020087b0 | OSi_InsertAlarm | 16 | Identifier-only patch. |
| func_020088dc | OS_SetAlarm | 11 | Identifier-only patch. |
| func_02008948 | OS_CancelAlarm | 10 | Identifier-only patch. |

OS_InitAlarm (func_02008760) is the sole no-op: its existing body only accesses external symbols, fixed array indices and constants, so there is no eligible local binding to rename.
