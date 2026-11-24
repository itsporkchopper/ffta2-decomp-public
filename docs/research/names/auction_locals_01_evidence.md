# Auction scoped identifiers 01

Read-only proposal at naming **ba33c232**: **28 productive registered ov004 C owners,119 declaration bindings,527 identifier-token edits,0 no-ops**. Source root `/Users/jocole/misc-repos/ffta2-decomp-naming` resolves to the naming worktree. The initial freeze preceded checkpoint20 commit at15e92cf9 plus exact EFX42,Menu34 and80 global substitutions. The coordinator confirmed ba33c232 preserves those exact owner bytes,and all28 current SHA256 values were rechecked against the immutable initial copies. `auction_locals_01_commit_confirmation.json` records this transition;the original initial freeze is preserved.

Only research artifacts,immutable base copies and proposed copies were written. No production/source/config modification,Git mutation,compiler code generation or build occurred. Clang syntax/AST/layout inspection and patch dry-run are read-only. The coordinator's full-ROM gate was running when this package was prepared;this package claims no gate result.

## Scope and evidence

The selected owners are28 of the33 corrected OverlayExtra01 Auction functions. Both variadic free adapters,the tiny texture/palette allocator adapters and ReleaseMainGraphics are excluded:the latter offered only loop-counter expansion. There are no main/other-overlay owners,no new global/function names and no helper-type changes. Every changed name is a parameter,local or proved field. Loop indices remain short where expanding them adds no concrete role;bidder scan indices are named because they are also returned state and distinguish bounds/fallback behavior.

All20 prior scoped maps,including EFX02 and Menu01,were normalized through the current registry and checked for owner overlap:zero. All28 active owners have exactly one complete registered C .text range in ov004,with actual ARM address/size equal to their original discovery symbols. No active assembly owner is represented by stale C. `auction_locals_01_extra_verify.py` independently reconstructs each current base from its immutable anonymous OverlayExtra01 discovery file using current registry identifier substitutions alone,excluding comments and literals. No original discovery snapshot is rewritten.

The exact per-binding selections and role evidence are in `_map.tsv` and `_plans.py`. Clang declaration identities select each binding rather than replacing matching words globally. `_evidence_hashes.json` freezes the corrected OverlayExtra01 discovery/independent semantic/ROM/ABI records plus current actual allocator,SpriteResource,MenuGraphics,text and Auction lifecycle/context models. Reference copies preserve consulted source/config bytes.

## Allocation hooks and sprite ownership

Primary/read parameters become sizeBytes;their signed in-place conditional negation and machine wrapping remain unchanged. Work uses signedSizeBytes,sizeBytes and fromFront. These describe the actual operands of Mem_AllocFromHeap:the third literal4 is unused;fourth0 requests signed alignment-0x20 and nonzero requests+0x20 when allocation is reached. Mem_AllocSigned is separately a two-input(heapId,signedSize) wrapper;the real signed alignment input belongs to NNS_FndAllocFromExpHeapEx. No API is changed.

SpriteResource_AllocBuffer first calls the primary hook and returns a nonzero result;only zero reaches the work hook with the same input. Direct table/frame work-hook uses also remain proved. No cause for a particular zero result is inferred. Original tail-BX r0 returns remain implicit despite void C drafts and extern prototypes.

The dedicated cached-node view permits animation,animationId and inUse;the fields flow to SpriteAnim_Create/SetDirection and SpriteAnim_Release. Context cachedSprites/currentSpriteEntry and command fields animationId/direction follow actual queue consumers. Context resourceId is the halfword forwarded as SpriteAnim_Create's first resource component. Raw f3a,key byte array,padding,opaque state bits and mixed helper types remain unchanged. The unused commands field in that same partial view follows the already-proved context+0x90 command-list contract;no full context/global struct is invented.

FindOrRecycle preserves search-without-reservation,tail selection,attachment unlink,list removal and release order. ProcessSpriteAnimationCommand preserves its opaque0x1000 query result,the direction path and unreachable return. FindFreeSpriteCommand still only searches24 entries without marking one. Queue commandKind is actual type0 dispatched by Auction_ProcessSpriteCommandQueue;animationId/direction match its handler.

**flagA and flagB retain those exact names.** Original QueueSpriteAnimationCommand receives r0=context,r1=animation ID,r2=direction,r3=flagA and entry[sp]=flagB. MOV r5,r3 at02133904 saves flagA;LDR r0,[sp,#24] at02133950 reads the fifth input after its six-register push. No argument order,type,prototype or flag interpretation is changed. UpdateTask/pauseUpdates refer only to actual Task_Pause/Resume on the saved update task,not the separate draw task.

## Graphics and tilemap bindings

Main graphics fields paletteRequest,characterRequest,firstTilemapRequest,secondTilemapRequest and optionalTextObjectId follow actual finish/queue/poll/release/text consumers at offsets0,24,48,70,b0. The A24 fields deliberately retain raw names because one partial type represents palette and character views with different field contracts. A28 options/flags likewise remain raw. resourceRequest is deliberately generic where one local addresses both request forms. heapId is the actual first allocator input and request heap value.

The global+4 field is named auxGraphics only in existing partial G views whose concrete consumers are the auxiliary sprite request,palette request and four blink records. This does not claim whole gAuction storage/layout. Opaque settings bit4,resource selector IDs,clear/retention options and exceptional paths remain exact. Load completion and GPU transfer polling remain separate;task/yieldCallback only describe their concrete wait callback. The existing block-local one constants remain unchanged.

Upload text locals messageSelector/messageId describe only the actual byte-to-message mapping20->32e8,otherwise+32c8. No bidder category or saved-name meaning is assigned.

Tilemap/tileOffset/tileCells,baseGlyph/glyphOffset and topTile/bottomTile identify actual u16 stores. Two-digit signed division/remainder10,second-row+20,OR5000,row stride32,unchecked inputs and truncation all remain exact. TwoColumnTileBlock takes full tile words;it is not narrowed to glyph-only indices.

## Bidder scans,blink records and text

BidderIndex,bidderId,slotIndex,lowerBound/upperBound and selectedSlot/fallbackSlot follow existing Auction_IsBidderSlotActive and actual signed-byte ID comparisons. Ascending/descending selectors retain their nonuniform sequential algorithm:each active slot may return early on Rand%50<randomThreshold;otherwise the last visited active slot is fallback. Threshold is not called a percent or uniform probability. Inclusive bounds,sentinel4,no-match bidder6,signed-byte extension and unchecked ranges remain unchanged. Global q is not renamed:only its local loaded value becomes auctionState.

The four8-byte auxiliary blink records expose active,drawAttribute,toggleCounter,alternateFrame,firstMetadataIndex and secondMetadataIndex through actual initialization and MenuGraphics_DrawSubSprites uses. toggleCounter is still signed8-bit;the original24-call comparison/reset/XOR1 and fixed anchors128/96 are unchanged. No gameplay indicator category is assigned. Finder does not reserve;Deactivate clears only active. StartBlinkSprite's hidden r0 pointer is retained in original code and saved by its callers,while its C draft remains void with no added return or guard.

Text naming is restricted to messageSelector,gridX/gridY,descriptor,xPixels/yPixels and messageString. Msg_GetString supplies the string field;the special selector1 saved-metadata path is preserved. The actual text constructor copies those coordinate words and parses the string. Other descriptor fields,flags,default writes,u16 truncation and expression order retain their raw forms.

## Verification

`auction_locals_01_generate.py` parses both stages with Clang ARMv5TE. Complete pre/post declaration kinds,canonical types and order agree under exact offset mapping. Complete DeclRefExpr/MemberExpr target multisets,including unchanged references and external references,agree. Changed declaration names are verified at their transformed positions. Global/function/helper-type identifiers remain unchanged.

An independent lexer compares all tokens including whitespace,comments,character/string literals,operators,numbers and directives. Only527 selected complete identifier tokens differ. Descending-offset reversal exactly reproduces every base. No cast,type,declaration order,array bound,bitfield width,padding,expression,control flow,pragma,macro or literal changes. All28 owners have no local define/undef or selected macro spelling/expansion edit.

`auction_locals_01_extra_verify.py` obtains complete ARM record layouts for every base/proposed pair. Offset,bitfield-offset,nesting,size and alignment signatures match across all28. Raw layout dumps are preserved under `_layouts`.

`auction_locals_01_verify.py` independently reconstructs every unified patch hunk,checks all immutable base/proposed hashes and passes patch --dry-run -p1 for28 exact files without offsets,fuzz or rejects. All current production bytes equal the immutable bases.

The supplemental ROM package checks original main and ov004 images against extracted originals and discovery hashes. All111 proposed-function relocations and58 module-qualified incoming references are checked by exact literal targets or decoded ARM branches;the selected-owner subset is retained in `_rom_proof.json`. Seven actual allocator callback words are checked. Overlays share load addresses,so main/ov004 module identities are explicit and no other overlay's same-address bytes are substituted. The21 original Mem_AllocFromHeap words,zero-primary-result fallback words,queue r3/fifth-stack words and blink r0/caller-save words are independently checked again. These checks preserve underdeclared ABI quirks rather than repairing C signatures.

Review inputs: `auction_locals_01.patch`, `_map.tsv`, `_plans.py`, `_manifest.json`, `_base_hashes.tsv`, `_token_audit.json`, `_rom_proof.json`, `_evidence_hashes.json`, `_initial_freeze.json`, `_commit_confirmation.json`, immutable `_base/src/ov004`, `_reference_sources` and `_proposed/src/ov004`.
