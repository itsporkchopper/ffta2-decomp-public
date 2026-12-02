# Third-party code in the native port

khdays-port (https://github.com/yokimitsuro/khdays-port), MIT licence,
copyright (c) 2026 Yokimitsuro and contributors; full text in
`port/LICENSE.khdays-port`. The source revision is 2037f79
(release 0.1.5) except where listed below.

| Here | khdays-port |
|---|---|
| `tools/native/references/*.py` | `port/tools/references/*.py` |
| `port/compat/khdays_references.h` | `port/compat/khdays_references.h` |
| `port/sound/channels.[ch]` and `port/sound/mix_ds.[ch]` | `port/sound/` |
| `port/sound/snd7*.[ch]` | `port/sound/` |

The original ARM7 driver was run for comparison with the interpreter from
`native/runtime/{arm,snd_driver}.[ch]` at 49955209. The comparison build
remains in git history at df95a9109.
