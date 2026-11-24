# EFX node scoped bindings 03

Read-only future-checkpoint proposal at committed naming **6b51c4c244f220003ca34867a804baaeb2b1cb1c**: **22 main ARM C owners,96 genuinely new declaration bindings,415 identifier-token edits,0 no-ops**. Source root `/Users/jocole/misc-repos/ffta2-decomp-naming` resolves to the naming worktree. Registry2775,canonical ledger2584 and26 durable scoped maps were observed and hashed. The coordinator reported gate24 PASS for this baseline;this proposal is for a future checkpoint and makes no proposed-code gate claim.

Only research artifacts,immutable base/reference copies,proposed copies and read-only inspection outputs were written. No production,Git,full-build,config,docs or records mutation occurred. No EFX06 whole-function alias is applied in these source copies. Future alias composition remains unperformed and requires the coordinator's explicit stage notice.

## Selection and exact identities

All25 raw candidate bodies were read. Their proposed whole-function names are not proof of any new binding. The actual allocation/copy/bind bodies,packed-record producers,indexed table consumers,constructor/pool/link producers,reference add/remove/request pair,and node/sequence release consumers establish the names proposed here.

The selected22 original symbols and exact original declaration offsets/kinds/scopes were announced before deep edit proof. Original100 declaration identities and all22 raw source SHA256 values are preserved in `_initial_freeze.json`. Three candidate owners were excluded:0202bbbc has no scoped declaration to improve;0202bbf4 has an already meaningful table field and unclassified group/backing-pointer contract;0202bc64 offered only a simple counter and meaningful tab. Held0202e964/0202fe54 and separate UnitExtra01 owners remain outside this scope.

Of the100 screened identities,three remain unproved and unchanged:0202e8c8 parameter v and O.f0d,and0202fac0 L.b0d. Their evidence shows a retained/returned byte at node+0x0d,not a proved serial/handle meaning. The original three-identity receipt `_identity_exclusions.json` is preserved. A separate additional receipt `_meaningful_binding_exclusion.json` retains already meaningful activation parameter idx without refinement. Final accounting is **100 -3 unproved -1 meaningful retained =96 new bindings**. No existing binding is corrected,refined or recounted.

All26 durable maps and every observed preserved/pending research map were screened after current registry alias normalization. Candidate whole-function name pairs are used only to detect reservation collisions,never as semantic proof or source composition. There are zero independent selected-owner overlaps,so there is no prior partial-owner binding to supersede. Existing id,kind,size,idx,cnt,old,tab,buf,head,tail,next,prev,mode and most simple indices remain unchanged.

A parallel Unit namespace input archive contains one exact byte-identical copy of this current proposal's map. It is explicitly hashed and classified as a self-proposal copy,not an independent prior binding. Every other observed map is checked;nonidentical self copies cause refusal rather than being skipped by basename.

## Resource tables and packed records

Actual allocation/zeroing establishes512-byte tables holding128 pointers. Actual allocation and clear loops use indices1..127;slot0 behavior and unchecked nonzero requested indices are preserved. Descriptive resource terms identify these table records and constructor inputs,not subtype,color,parent-child category or a general ownership/lifetime contract.

The first family retains its already meaningful tab,kind,id and size names. Its new local resource is the concrete allocated record installed in that table. Copying names the packedRecord,payloadBytes,kindValue,resource and copyBytes from the actual four-byte header and byte-copy operations. Signed8 header kind ->u16 local conversion is preserved. Allocation writes metadata first,then the payload copy can overwrite it;no post-copy metadata repair is introduced. In-place binding retains its exact header stores,table installation,relocation and return arithmetic.

The second table's opaque p fields become resourceTable because the initializer,allocator and copy/bind consumers access that same first-pointer slot. Existing buf stays unchanged. tableState merely names the loaded control pointer in its existing partial view;no full object/extent is claimed. Resource-group flags and backing scalar fields remain raw. Freed table pointers are not newly nulled.

Header resourceId and kindSelector names follow actual table indexing and the byte stored at resource+0x222,which the actual relocation dispatcher switches on. Selector values remain unclassified. Embedded payload and one-byte payload[1] views keep their exact types and extents;the names do not claim ownership of arbitrary n-byte tails.

Copy captures old before an allocator can free that table entry;the later walker uses that old value for comparisons. Existing old is retained,and no dereference or validity/lifetime promise is added. Requested ID0 auto-search,header/payload overwrites,original integer/pointer casts and all error/return behavior remain exact.

## Reference records and omitted pending copies

Actual0202f6a8/0202f728/0202f804 plus their producers/consumers establish referenceRecords,contextIndex,releasePending,referenceRecord and nextRecord. id and cnt are already meaningful and stay unchanged. Context storage remains signed8 and count remains signed16;formal inputs remain full s32. No input masking,range check,saturation or overflow handling is added.

Add and Remove compare the **full32-bit stored key with the full input**,and compare the signed context byte with the full context input. Add increments cnt or fills the first -1 record,setting count1 and pending0. Remove decrements count and compacts only when count is exactly0 and pending is set. Other outcomes return their original1 status.

Request instead masks **only the stored key to its low byte**,then compares it with the **untruncated input**. A zero-count matching record is compacted;nonzero count sets pending. This does not imply identical input domains for Add/Remove/Request or that count is unsigned.

**Both compaction paths copy only key,context and count. They omit copying the pending flag.** Physical destination flag contents persist. Tail sentinel stores,first-sentinel termination,return codes,non-copied fields and all original quirks are preserved. releasePending names the physical request marker's observed read/write role;it does not guarantee that a logical record's marker follows it during compaction or establish a stronger general object-lifetime contract. Fresh original instruction checks record the exact32/8/16-bit stores and absence of a flag-copy store in each path.

## Separate compound-key anchor

`_compound_key_anchor.json` and `_compound_key_disasm.txt` preserve20 complete registered primary source/ROM models. They are separate from the unproved node byte0x0d and do not infer its role from an existing API spelling.

The actual command starter loads a signed8 counter at sequence+0x6e and passes it to the command initializer,which stores the promoted value in signed16 command+4. Actual02039214 and0203a254 construct either that signed value or value OR(descriptorByte<<8),then pass it as activation's fifth input. Nested activation propagates its source node's full key. The constructor stores its **sixth C input a5**,entry[sp,#4] after four register arguments,as a32-bit node word at+0x10.

The full-width node finder compares that word. Add/Remove track the full word. Node release forwards the full word and signed context to Remove and then,when permitted,to transform release. Actual command-serial release callers invoke the existing BySerial/ExceptSerial walkers,which compare only the stored low8 bits against the untruncated signed input. Request has the same stored-low-byte/full-input distinction. Sequence cleanup can pass command serial alone or OR the descriptor byte shifted8.

Transform records differ:they store a **u16 key** and signed8 context. Their find/release comparisons use the stored u16 against an untruncated argument word. A full key forwarded by a node is not proof of32-bit transform storage. No accepted serial domain,universal roundtrip,release guarantee or signed-counter reachability assumption is introduced.

The existing BySerial spelling is supported only as the observed command-serial selector operation through those actual callers. No primary contradiction requiring an identifier correction is established here;no correction is proposed. The spelling itself is not proof of serial semantics for byte0x0d. Its exact limited assessment is recorded separately in the anchor.

## Node pools,activation and walkers

Actual0202dd74 pool constructors allocate/tag linked elements,store backing allocation at node+0xf4,free-list head+0xfc and active-list head+0xf8. Actual0202ed64 removes a free entry and attaches it at the active head or tail;02031abc moves an active entry back onto the free list. These producers establish elementPool,freeElements,activeElements and prev/next links at element+0x14/+0x18.

The release walker reads the **pool's first element tag**,not a resource pointer,to select its original raw case set. It repeatedly releases the actual mutated active head only for those cases. Other values retain their original return behavior. The reset frees backing storage and performs the exact original stores;byte0x0d,v,pad100/tail,flags,other defaults and literal0x1000 remain raw.

Actual paired tables feed the node constructor's two resource pointers at0xec/0xf0. The count at packed resource+0x252 is used by the permitted pool-allocation cases. The activation key follows the actual constructor/finder dataflow;the signed node+0x10b context is consumed by the reference pair. sourceObject is the actual nullable source runtime pointer passed by current callers,without assigning a parent-child category. Existing idx and raw r2/r3/s1,sequence tag and returned0x0d byte are unchanged.

Activation-slot arrays are named only by the paired resource indices they feed. Existing mode,k,h40,r5/r6 and object fields remain raw. In particular,r5 modifications in selector1/3 carry into later slots;there is no per-slot reset or time-unit reinterpretation. Signed threshold casts and original eight-slot control remain exact.

The resource-pointer walker names old/new resource values and the two constructor-established node resource fields. Its element-field update remains **if/else-if**,so simultaneous matches are not both replaced. It is not strengthened into a complete lifetime/rebinding guarantee. Save-next list traversal remains exact. The draw walk's local nextInTraversal can mean physical next or prev under the raw2-bit selector;the actual link fields and initial head-null guard are preserved.

The source-resource query names only the actual loaded source object and its resource pointer. Raw selector0/1/7/default behavior and u16 results are unchanged. Membership remains pointer-identity search,not ownership. The clear-command payload comes from actual resource-parser case0x900;the extra argument to a no-argument release-all callee and the original input+2 result remain unchanged. No prototype or dispatch ABI is repaired.

## Strict verification

The generator resolves exact Clang ARMv5TE declaration identities,all DeclRefExpr/MemberExpr references,complete declaration kinds/types/order,and complete semantic AST shape including operators,casts,literals,calls and control. No capture construct exists in these C bodies;all declaration scopes and complete reference targets remain exact. Selected original identities equal the original100 minus the two separately preserved exclusion receipts. All96 are new and disjoint from prior scoped owners.

An independent lexer compares every token,including whitespace,comments,strings,literals,operators and directives. Only415 selected complete identifiers differ. Exact inverse edits restore all original bytes. Macro/directive bytes are unchanged;there are no selected macro spelling/expansion edits. Global/function/external identifiers,helper types,labels,padding,arrays,bitfield widths,signedness,expressions,ordering and incomplete ABI remain exact.

Complete ARM record-layout dumps agree for every base/proposed pair,including bitfield offsets,nesting,sizeof and alignment. Strict independent reconstruction of every patch hunk equals the proposed copies. Patch dry-run passes all22 exact current files without offsets,fuzz or rejects. Every current production owner still equals its immutable measured raw base.

Fresh module-qualified inspection verifies22 complete registered main ARM C envelopes,56 outgoing references and36 incoming references across21 original module images. Eighteen critical reference-pair words,17 supporting bodies and the20-body key anchor are checked against original images and current primary model hashes. Active C registrations have no assembly shadow or overlapping function symbol. Module identity never comes from a shared numeric address.

The full generator,patch verifier,ROM verifier and supplemental audit passed through explicit `/usr/bin/python3`,observed Apple3.9.6. Exact executable,resolved path,version and command output are in `_runtime_proofs.json`. Patch/map/manifest bytes reproduce identically;no environment-change mechanism is inferred.

The source remains committed6b with registry2775/ledger2584 and no checkpoint25 aliases/scope patches. Names proposed for whole functions are only reservation identifiers. No future source alias composition is claimed. Apply only against exact base hashes,or perform a separately recorded namespace composition after the coordinator's notice.

Review inputs include the patch,map,plans,owner/binding inventories,initial100-identity freeze,both exclusion receipts,base/proposed copies,layouts,full token/type/reference/control/capture audit,ROM proof,primary references,key anchor,invariants,unresolved leads,runtime proofs,full hash inventory and final metadata. Root owns independent review,application and the future ROM gate.
