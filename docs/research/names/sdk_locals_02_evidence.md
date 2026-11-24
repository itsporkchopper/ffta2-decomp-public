# SDK local identifier patch 02

Prepared against current `/Users/jocole/misc-repos/ffta2-decomp-naming`, before the SDK pass02 global-name batch. 25 C functions reviewed; 23 changed files; 181 scoped binding renames; 668 identifier-token substitutions. No repository source was edited.

## Artifacts

- sdk_locals_02.patch: unified patch using original function-ID filenames.
- sdk_locals_02_map.tsv: function_symbol/scope/old_identifier/new_identifier/evidence per binding.
- sdk_locals_02_base_hashes.tsv: original and proposed SHA-256 for all 25 reviewed files, including no-ops.
- sdk_locals_02_token_audit.json: per-function counts, independent reconstruction result and patch SHA-256.

## Primary definitions read

The actual SDK models and implementation bodies were read before naming fields or parameters.

- [Filesystem file, directory position, entry and argument union models](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/file.h).
- [Archive/FAT/FNT model and read/write contracts](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/archive.h).
- [Thread queue model used by 32-bit SDK archive layout](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h).
- [ROM header regions and card read signature](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/card/rom.h).
- [Filesystem command bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c).
- [Archive memory callbacks, packed names and sync execution](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c).
- [ROM archive initialization and read callbacks](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c).
- [PXI message bitfields and callback signature](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/pxi/common/fifo.h).
- [PXI initialization and receive handler bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/pxi/src/pxi_fifo.c).
- [DMA fill and timing-check bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_dma.c).
- [Matrix/vector models](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fx/fx.h).
- [Affine inverse and vector multiplication bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx43.c).
- [BG screen/character address getter bodies](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c).

## Scope and union handling

- In FSi_SeekDirCommand, FSDirPos.own_id is the first halfword and indexes the FNT directory record; FSDirPos.index is the next halfword and tracks the first file. This distinction comes from file.h and the matched seek-directory assignment, not the old idx label. FSArchiveFNT start/index/parent matches the eight-byte table read.
- FSDirEntry has a union of file_id and dir_id. ReadDirCommand fields h4/h6 retain their placeholders because the same storage holds either a file ID or a directory own_id/index pair. No one-sided union meaning is assigned.
- In OpenFileFastCommand, F.w34 is read first as file ID and later overwritten as direct-open bottom. It remains w34. The local saved ID and distinct direct-open fields receive clear names.
- FSi_InitRom grouped state fields G.f8/fc/f10/f14 retain their placeholders; no ARM9/ARM7 overlay interpretation is assigned from declaration order alone. The DMA and lock fields have direct argument/return-value uses. ROM FNT/FAT fields are established by CARD_GetRomRegionFNT/FAT and FS_LoadArchive argument order, with the actual card/rom.h region definitions.
- FSi_WriteMemCallback original parameter dst is the input copy source: the actual MI_CpuCopy8 argument order and FS_ARCHIVE_WRITE_FUNC contract establish the rename to source.
- PXI packet fields preserve exact widths/order: tag:5, error:1, data:26, matching PXIFifoMessage. Local message and saved interrupt variables remain separate bindings.
- Matrix source components are named from the actual row-major MtxFx43 definition. The reused k1 becomes generic term because it holds several cofactor/translation intermediates; stable inverse terms are named by destination component rather than claiming mathematical minor indices.
- The same short identifier can name a member and an unrelated local: e.g. seek-directory T.b becomes index while local b becomes fntEntry; file q becomes archive while parameter/local bindings are handled separately. All scopes are explicit in the map.

Conventional indices i and coordinate locals x/y/z remain unchanged. All pad fields, field order/types, qualifiers, declarations, expressions, casts, constants, comments and whitespace remain unchanged. No inline helper or macro renames are needed in these files.

## Verification

1. `patch --dry-run -p1 -i .../sdk_locals_02.patch` succeeds against the naming tree for all 23 changed files.
2. Independent unified-diff reconstruction checks every context/deleted line and reconstructs proposed files entirely in memory. All 25 original byte hashes and proposed hashes match the manifest.
3. Independent C token comparison verifies 668 changed pairs, each an identifier pair declared in the scoped map. Every other token, whitespace segment, comment and string is identical.
4. Function/global symbol names, typedef/tag identifiers and padding identifiers retain their original text.
5. No compilation or ROM build was run; root applies this patch before global renames and performs the function checks and full-ROM gate.

Patch SHA-256: `1a80a4f6cb32cacc484d10fa2694cfcf505e0fc60c4c7b0b6aeb1c1b00c4daaf`.

## Function inventory

| Original symbol | Verified API | Binding renames | Result |
| --- | --- | ---: | --- |
| func_0200b028 | FSi_StrNICmp | 5 | Identifier-only patch. |
| func_0200b16c | FSi_ReadFileCommand | 11 | Identifier-only patch. |
| func_0200b198 | FSi_WriteFileCommand | 11 | Identifier-only patch. |
| func_0200b1c4 | FSi_SeekDirCommand | 18 | Identifier-only patch. |
| func_0200b25c | FSi_ReadDirCommand | 19 | Identifier-only patch. |
| func_0200b918 | FSi_OpenFileFastCommand | 15 | Identifier-only patch. |
| func_0200b998 | FSi_OpenFileDirectCommand | 8 | Identifier-only patch. |
| func_0200b9c0 | FSi_CloseFileCommand | 0 | No-op: no parameters/locals/fields. |
| func_0200b9c8 | FSi_GetPackedName | 5 | Identifier-only patch. |
| func_0200ba20 | FSi_ReadMemCallback | 5 | Identifier-only patch. |
| func_0200ba3c | FSi_WriteMemCallback | 5 | Identifier-only patch. |
| func_0200bd04 | FSi_ExecuteSyncCommand | 6 | Identifier-only patch. |
| func_0200c5e8 | FSi_OnRomReadDone | 2 | Identifier-only patch. |
| func_0200c60c | FSi_ReadRomCallback | 4 | Identifier-only patch. |
| func_0200c6d8 | FSi_InitRom | 10 | Identifier-only patch. |
| func_0200ab20 | PXI_Init | 0 | No-op: no parameters/locals/fields. |
| func_0200ab2c | PXI_InitFifo | 6 | Identifier-only patch. |
| func_0200ad24 | PXIi_HandlerRecvFifoNotEmpty | 7 | Identifier-only patch. |
| func_02008fb4 | MI_DmaFill16 | 5 | Identifier-only patch. |
| func_020090a0 | MI_DmaFill32Async | 5 | Identifier-only patch. |
| func_020092e0 | MIi_CheckAnotherAutoDMA | 4 | Identifier-only patch. |
| func_020016b8 | MTX_Inverse43 | 21 | Identifier-only patch. |
| func_02001d18 | MTX_MultVec43 | 3 | Identifier-only patch. |
| func_020047e8 | G2_GetBG3ScrPtr | 4 | Identifier-only patch. |
| func_02004988 | G2_GetBG2CharPtr | 2 | Identifier-only patch. |

No-ops: FSi_CloseFileCommand (func_0200b9c0) is a constant-return ignored-argument stub; PXI_Init (func_0200ab20) is a no-argument forwarding wrapper. Neither has an eligible scoped binding.
