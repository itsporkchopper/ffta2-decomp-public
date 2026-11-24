# Script scoped naming pass02

Read-only scoped identifiers against baseline3c6d1144 after Script04 global/function names were applied. Coordinator confirmed gate9 passes original SHA-1 and main remains clean at this exact commit with no extra integration delta.30 owners reviewed:26 changed,4 explicit noops;149 declaration bindings renamed across683 identifier tokens. Source hashes are authoritative and were rechecked after proposal creation.

Only build/research artifacts and proposed copies written. No production edits,git operations,compiler code generation or builds. Apply only after root review/gate9,which coordinator reports complete. No SDK07/Script05 global proposals included.

## Evidence discipline and coordination

Exoskeleton SCAN: Script04 source/caller/ROM evidence establishes event manager ownership,queue phases,managed name-entry,coordinate path format,map-view interpolator and projection pair. Assumptions requiring verification: all selected files still match that state; different extern G views of manager control belong to distinct records; interpolation/coordinate names do not require unknown flag or easing meanings. VERIFY: reread all30 owners and direct models/callers including EventScript_UpdateQueueTask,CreateTask,Start,KillThreads,IsThreadRunning,UpdateTask; NameEntry_Start/IsDone in overlay12; public map view APIs,LineStepper_Init/Step,FX_Sqrt/GetSqrtResult and projection consumers. Snapshot/model assumptions confirmed. Ambiguous derived-view members,mode word+8,unknown path byte0 and mixed-unit interpolation temporary were excluded. No unproved role accepted.

Coordinated exact30-owner set with name_script_04,who confirmed Script05 discovery is globals only and has no owner overlap. Script05 actor queue/direction/appearance/palette owners are all outside this set. Checked8 prior scoped-map files through current tools/renames.txt normalization,including vm_locals_01;zero prior owner overlaps. No sound,heap,render or SDK scoped owner repeated.

## Manager control versus allocated manager

Outer gEventScriptManagerControl record has two words:{manager,queueTask}. Constructor/destructor of the manager use an existing extern pointer alias of first word; queue task create/destroy use a two-word G record. In those two files,G.f0 becomes manager and G.f4 queueTask. These are different from the inner allocated manager G in getter/thread/path helpers. No extern declaration is generalized and no records are merged.

Init allocates/zeros0x49c bytes. Inner prefix holds primaryTask+0 and12threadTasks at+4..+0x33. EventScript_UpdateQueueTask stores primary EventScript_Start result at inner+0 and polls it until gone. KillThreads and IsThreadRunning establish the twelve task handles and empty-1 sentinel. ResetThreadSlots names its corresponding fields but still only writes-1;it does not kill tasks. Loopi remains unchanged. Origin scene is an independently typedu16 at manager+0x47c,initialized by Scene_GetCurrentId and read by queue completion routing. Getter/setter names preserve type/null guard and do not label unknown adjacent fields.

Queue phase is shared EventScriptState byte+0x36,not a manager pointer or task scheduler status:0idle,1start requested,2preparation,3primary task running,4completion. RequestQueueStart only sets1 for nonempty saved queue. Reset clears phase and invokes a still-anonymous associated manager-byte setter. Phase field alone becomes queuePhase. Existing flags and all other state fields remain unchanged; IsQueueActive already expresses phase!=0 and is an explicit scoped no-op.

## Managed name-entry

NameEntry_StartWithOverlay parameter becomes mode because actual wrapper passes it unchanged to overlay12 NameEntry_Start,and only value1 owns an extra slot12 overlay load. No character/clan mode labels are inferred. Poll calls NameEntry_IsDone and releases only gNameEntryOwnsOverlay ownership;it has no scoped bindings to improve and is a no-op. Overlay implementation guards gNameEntryWindow,passes unchanged mode into UI creation,and IsDone is window-handle-zero.

Packed EventScript_OpStartNameEntry changes only self to context. cmd is already meaningful and retained. It stores poll at context+0x1c and empty cleanup callback at+8; EventScript_UpdateTask callback-wait case21 proves those roles. No empty-hook name,command schema,type or callback signature changed.

## Coordinate path model

Manager paths occupy17*0x40 bytes at+0x34,ending+0x474. EventPath_GetBuffer bounds index0..16 and returns this exact slot; only pathIndex and manager pointer local are named. Existing G prefix/tail/padding fields are retained because the getter does not interpret them.

Each4-byte E record has unknownbyte0,endMarkerbyte1,tileXbyte2,tileYbyte3. endMarker0xff identifies terminal record with duplicated endpoint coordinate. BuildStraight and movement consumer02095470 establish tile-plane coordinate semantics. End marker is not called a generic flag or guessed bitmap. Fielda stays anonymous. No new shared struct or layout is introduced.

BuildStraight parameter pathIndex/startX/startY/endX/endY and locals path/point/pointCount/axisDistance/coordinate/lastX/lastY follow actual axis-aligned inclusive point generation. coordinate ranges along either axis and is deliberately not called onlyX or onlyY. endpoint equality/distance checks,sourceendY reassignment,signedu8/s8 behavior and extra terminal write are unchanged. Distance15 still emits16points plus terminal despite slot/node scan limits; this pass does not fix or normalize the boundary.

LoadDefinitions reads packed2-byte concatenations or3-byte straight records; byte2 highnibble is endY. Only definitions pointer/endY temporary change; bounded loopi and all numeric parsing unchanged. GetNodeCount scans maximum16records and returns terminal index or-1.

FindSharedEndpoint reads starts/terminals of firstPath/secondPath and writes two matching endpoint indices. firstX/firstY/secondX/secondY change which endpoint they hold as scanning proceeds,so they are not mislabeled start-only/end-only. point is the currently examined record.

Concatenate L firsttwo bytes become firstEndpointIndex/secondEndpointIndex because FindSharedEndpoint writes outputbytes0/1 through &L. Arrays b1/b2 become firstPathCopy/secondPathCopy based on actual source copies,while their original declaration order(second beforefirst),u8 alignment,array extents and stack shape are untouched. joinData contains these endpoint indices/copies. Destination and copy pointer aliases are bound to exact declarations;no generic p/s/d1 token substitution. Counts and terminal point roles follow their actual copies. Unusual secondCount*4-1 byte copy and all original branch/overflow behavior remain literal-identical. Bitmap helper020915b8 stays anonymous.

CopyPoints names destination/source,pathIndex,reverseOrder,pointCount and lastX/Y. Reverse loop reads points backwards and rebuilds terminal;forward loop copies only coordinate pairs and propagates terminal. It still does not copy unknownbyte0 or arbitrary nonterminal marker values. Conventionali remains unchanged.

## View interpolation model

Map_GetViewPosition reads context+0x20/+0x22; public Map_SetViewPosition and MoveViewPosition forward these coordinates and own interpolator at+0x68. Map_IsViewMoving tests activeu16 at context+0x78. Map update loop advances interpolation then forwards outputs to MapView_SetPosition.

M header is20bytes:startX/startY/endX/endY at0/2/4/6,unclassifiedword+8,interpolationMode+c,stepCountu16+0x10,elapsedStepsu16+0x12. Two22-byte LineStepper objects follow at+0x14/+0x2a;existing M header-only typedef remains unchanged. Unclassifiedf8,which constructors write0/1,remains anonymous rather than receiving a guessed semantic flag. Mode0 uses existing lookup table,mode1 initializes/steps lines;no easing curve or category name inferred.

Timed initializer stores requested stepCount. Speed initializer uses doubleddx/dy,FX_Sqrt((dx²+dy²)<<12),then computes count from distanceFx12/4096 and speed with minimum1. Read FX_GetSqrtResult confirms fixed12 output from hardware scaling;distanceFx12 is distance of those doubled deltas. Speed gets no pixel/frame/wall-clock unit. Original signed widths,casts and overflow behavior are intact.

UpdateMove increments elapsedSteps,computes viewXOut/viewYOut and clears stepCount at normal completion. localx is copied startX;px/py are weightedDeltaX/Y before divide4096. Multi-unit t first holds elapsed ratio scaled16384 and then table weight;it deliberately remains t to avoid assigning one false fixed-point format. dx/dy are already meaningful.

MapView_SetPosition changes only o to mapContext. Existing x/y/cx/cy remain. Derived Q.a/b at+0x11c/+0x11e and G.f word at+c are retained because detailed derived-coordinate and flag meanings were not established here. CancelMove only renames its pointer move and still clears+0x10 with original raw access;no typed view inserted.

## Ground tiles,world coordinates and projection

EventScript_OpMoveMapViewToUnit obtains two ground-tile coordinates through Unit_GetTilePosition and supplies first/third projection inputs;second input comes from map height. Other direct terrain/actor consumers pass tileX,height,tileY in the same order. Unit actor world position stores horizontal axes at first/third positions and height second. This establishes names without interpreting terrain cell flags or slopes.

WorldToTile maps worldX/32 to tileXOut,worldHeight/16 to tileHeightOut,worldZ/32 to tileYOut. TileY means second ground-map coordinate,not vertical height. TileToWorld applies tileX*32+16, tileHeight*16, tileY*32+16. ProjectTilePosition forwards those exact values.

ProjectWorldPosition uses actual signed shifts:screenX=(worldX-worldZ)>>1 then+512;screenY=((worldX+worldZ)>>2)-(worldHeight>>1) then+256;depth=worldX+worldZ+128. Output pointers can be null independently. Names screenXOut/screenYOut/depthOut reflect shared projection used by map,sprite and effect callers,not VM ownership. All original inputs16/32bit,signed rounding,casts,null guards and omitted extern arguments preserved. No slope/surface flags or arbitrary unit properties named.

## Identifier/binding proof

Generator parses original/proposed text with Clang armv5te-none-eabi syntax-only AST. It selects exact ParmVarDecl/VarDecl/FieldDecl IDs within owning function/record and edits each declaration plus only DeclRefExpr/MemberExpr references to its ID. Complete pre/post reference multisets include unchanged bindings;transformed declaration positions,kinds,types/order match. Expected new declaration names are checked at exact adjusted offsets.

Same-spelled proposed parameters/members in interpolation(initializer startX/etc) remain separate C namespaces. Local endpoint/path aliases and reused generic E/G/M names across files are scoped by their declaration IDs. No text-wide token replacement is used. All30 files have no local macro definitions/undefinitions and no selected token comes from an expansion; included header macros remain unchanged.

Independent lexical scan verifies every token including whitespace,comments,strings,numeric constants,casts,operators,pragmas and punctuation. Only complete selected identifier tokens differ. Reversing683 edits reconstructs each original byte. Types,array extents,padding,bitfield widths,member/declaration order,control flow and logic remain unchanged.149 counts declaration bindings,not token occurrences.

Verifier independently parses unified patch hunks,reconstructs26 changed files from immutable sources,and checks all30 base/proposed SHA-256 pairs. Four noops have identical hashes and no invented patch hunks:NameEntry_PollAndReleaseOverlay,EventScript_InitManager,EventScript_ReleaseManager,EventScript_IsQueueActive. patch --dry-run passes with no offsets/rejects. Exact map/hashes/proposed copies/generator/verifier are saved alongside requested artifacts.

## Reviewed owners

| Owner | Bindings | Identifier edits | Status |
|---|---:|---:|---|
| `NameEntry_StartWithOverlay` | 1 | 3 | changed |
| `NameEntry_PollAndReleaseOverlay` | 0 | 0 | reviewed_noop |
| `EventScript_OpStartNameEntry` | 1 | 3 | changed |
| `EventScript_InitManager` | 0 | 0 | reviewed_noop |
| `EventScript_ReleaseManager` | 0 | 0 | reviewed_noop |
| `EventScript_CreateQueueTask` | 2 | 3 | changed |
| `EventScript_DestroyQueueTask` | 2 | 3 | changed |
| `EventScript_GetOriginSceneId` | 1 | 2 | changed |
| `EventScript_SetOriginSceneId` | 2 | 4 | changed |
| `EventScript_ResetThreadSlots` | 2 | 3 | changed |
| `EventScript_RequestQueueStart` | 1 | 2 | changed |
| `EventScript_ResetQueueState` | 1 | 2 | changed |
| `EventScript_GetQueueState` | 1 | 2 | changed |
| `EventScript_IsQueueActive` | 0 | 0 | reviewed_noop |
| `EventPath_GetBuffer` | 2 | 7 | changed |
| `EventPath_BuildStraight` | 12 | 127 | changed |
| `EventPath_LoadDefinitions` | 2 | 16 | changed |
| `EventPath_GetNodeCount` | 4 | 6 | changed |
| `EventPath_FindSharedEndpoint` | 11 | 70 | changed |
| `EventPath_Concatenate` | 25 | 119 | changed |
| `EventPath_CopyPoints` | 11 | 64 | changed |
| `MapView_SetPosition` | 1 | 7 | changed |
| `MapView_InitTimedMove` | 14 | 44 | changed |
| `MapView_InitMoveBySpeed` | 15 | 58 | changed |
| `MapView_UpdateMove` | 13 | 72 | changed |
| `MapView_CancelMove` | 1 | 2 | changed |
| `Map_ProjectWorldPosition` | 6 | 22 | changed |
| `Map_WorldToTilePosition` | 6 | 15 | changed |
| `Map_TileToWorldPosition` | 6 | 15 | changed |
| `Map_ProjectTilePosition` | 6 | 12 | changed |

## Completion check

All accepted model,ownership,unit and snapshot assumptions verified. Unknown flags,slopes,byte0,bitmap helper,derived views and mixed-unit temporary retained. No previous scoped-owner or Script05 overlap.30 immutable owner hashes,26 patch reconstructions/dry-runs,149 declaration bindings and683 identifier edits checked;4 noops included.

Patch SHA-256: `a4821dc41adbe0890cb17dc7602bc7e414f618c4df33de60e64dab3fd7bb0e74`.
