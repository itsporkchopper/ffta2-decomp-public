# Where the link's time goes (negative result)

Measured 2026-10-26 on the landing flags (no `-map`), linking all 7475
objects of main from a scratch directory (inputs read through symlinks,
output compared with the main build's arm9.o: identical). Patched wibo
(TLS fast path), load 35-95.

## Calls into wibo (WIBO_DEBUG=1 count, one link)

| call | count |
|---|---|
| WriteFile | 385,076 (272,731 for arm9.o, ~14 bytes each; 74,390 for the map when `-map` is on; 37,934 for warnings) |
| GetCurrentThreadId | 76,118 |
| GetFileAttributesA | 59,859 |
| GetFullPathNameA / CreateFileA / CloseHandle / ReadFile | ~22,450 each |
| GetCurrentDirectoryA / GetFileSize | ~14,950 each |

Path resolution almost never takes wibo's slow case-insensitive directory
scan: 37 lookups failed, none resolved case-insensitively.

The 37,934 warning lines are one message, "The name "T" has been used for
different structs/classes/unions", from DWARF type names the objects share
(`-sym on`).

## Experiments (user CPU of the link process)

| variant | user | sys |
|---|---|---|
| as built | 65-69 s | 11-12 s |
| `-w off` (no warning output, 38k fewer writes) | 67-68 s | 11-12 s |
| every object `objcopy --strip-debug` (no DWARF, output 1.6 MB instead of 3.9 MB) | 66-67 s | 5.6 s |

Neither the host calls nor the debug information account for the time:
it is mwldarm's own code running under Rosetta. Halving the output's
writes only halves sys time (~6 s). wibo-side work on file APIs would save
seconds at most; the remaining lever would be a different linker, which
the SHA-1 gate makes a large project. Not pursued.
