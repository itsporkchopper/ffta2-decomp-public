from pathlib import Path
import hashlib,csv,json,sys,re
R=Path('/Users/jocole/misc-repos/ffta2-decomp-naming');A=R/'build/research/names/naming-pass1';D=A/'ov006_world_map_overview_scope_01';S=D/'author_b1';O=D/'independent_review8';H=lambda b:hashlib.sha256(b).hexdigest()
def pin(p):
 b=p.read_bytes();return dict(path=str(p.relative_to(R)),sha256=H(b),bytes=len(b))
def load(p):return json.loads(p.read_text())
def dump(n,x):(O/n).write_text(json.dumps(x,indent=2)+'\n')
expected={'final_metadata.json':'e627b08213dac88e39e1312448fdb02a2449dfc8b19837f215b8586b8d04a77d','inventory.tsv':'4f3680f5442b5b022525adfabe458da6fcd716229ce947207377b689cf661da4','durable_requirements.json':'ef0734f3ed8aabe434be55502ad4a7c70fd1829f431a2fe94bf8328bc443a631','map02.tsv':'f04f0a6a1b2302cc61f5f936af7f50b23dbe08949a804b7ce6a6e7384f236835'}
for n,h in expected.items():assert pin(S/n)['sha256']==h
rows=list(csv.DictReader((S/'inventory.tsv').open(),delimiter='\t'));assert len(rows)==53
for r in rows:
 b=(R/r['path']).read_bytes();assert len(b)==int(r['bytes']) and H(b)==r['sha256']
rootp=D/'root_check/receipt.json';rh='5c3a7268df5ea0967dadeb7fd7057f9bf12626a1cdc623b0fc1d6f40291aa52a';assert pin(rootp)['sha256']==rh;root=load(rootp);assert root['exit_code']==0
assert root['reviewed_map_sha256']==expected['map02.tsv']
assert pin(D/'root_check/rebind.log')['sha256']==root['log_sha256']
for src,h in root['originals'].items():assert pin(R/src)['sha256']==h
for src,h in root['scratch'].items():assert H((Path(root['scratch_dir'])/src).read_bytes())==h
selected=load(O/'scratch_reconstruction_proofs.json');assert selected['identifier_edits']==533 and selected['owners']==5 and selected['primary']==138 and selected['tags']==15
for f in selected['files']:
 assert pin(R/f['base']['path'])==f['base'];assert H(Path(f['scratch_path']).read_bytes())==f['scratch_sha256']
 assert f['exact_reconstruction'] and f['exact_inverse'] and f['all_nonidentifier_bytes_exact']
# Rehash every recorded enclosing dependency pin, preserving actual field schemas.
checks={}
def scan(v):
 if isinstance(v,dict):
  if isinstance(v.get('path'),str) and isinstance(v.get('sha256'),str):
   p=R/v['path'];assert p.is_file(),str(p);z=pin(p);assert z['sha256']==v['sha256'],str(p)
   if isinstance(v.get('bytes'),int):assert z['bytes']==v['bytes'],str(p)
   checks[z['path']]=z
  for x in v.values():scan(x)
 elif isinstance(v,list):
  for x in v:scan(x)
for p in S.glob('*.json'):scan(load(p))
scan(load(O/'early_proofs.json'));scan(selected)
# Independently replay the29 current complete ROM envelopes and qualified physical edges only.
sys.path.insert(0,str(R/'tools'));import match,namegraph
G=namegraph.Graph.load(R);images={m:match.module_image(m) for m,_ in match.module_dirs()};models=load(S/'complete29_models_ROM.json');assert len(models['models'])==29
assert len(models['images'])==21
for m,v in models['images'].items():
 base,b=images[m];assert v['sha256']==H(b)
 if 'base' in v:assert v['base']==base
 if 'bytes' in v:assert v['bytes']==len(b)
physical=[]
for m in models['models']:
 assert pin(R/m['current']['path'])==m['current'];s=G.by_name[m['owner']];base,b=images[s.module]
 assert (s.module,s.addr,s.size)==(m['module'],m['address'],m['code_bytes'])
 assert H(b[s.addr-base:s.addr-base+s.size])==m['original_code_sha256']
 for e in G.out[s]:
  w=int.from_bytes(b[e.at-base:e.at-base+4],'little')
  if e.kind=='load':dst=w
  else:
   assert e.kind=='arm_call' and w&0xe000000==0xa000000
   off=(w&0xffffff)<<2
   if off&0x2000000:off-=0x4000000
   dst=(e.at+8+off+(((w>>23)&2) if w>>28==15 else 0))&0xffffffff
  assert dst==e.dst.addr+e.offset
  physical.append(dict(owner=s.name,module=s.module,site=e.at,word=hex(w),kind=e.kind,target=e.dst.name,target_module=e.dst.module,addend=e.offset,ambiguous=e.ambiguous))
# The author-only failed pointer parser is kept verbatim; no raw stderr file is invented.
failed=S/'check_Root_scratch_failed_pointer_spacing.py';corrected=S/'check_Root_scratch.py';precision=load(S/'scratch_checker_spacing_precision.json')
assert pin(failed)['sha256']==precision['failed_helper_sha256']
assert pin(failed)['sha256']!=pin(corrected)['sha256']
dump('enclosing_proofs.json',dict(status='PASS_ALL53_AUTHOR_ARTIFACTS_AND_RECORDED_DEPENDENCIES_CURRENT29_MODELS',author_metadata=pin(S/'final_metadata.json'),inventory=pin(S/'inventory.tsv'),author_artifacts=53,dependencies=list(checks.values()),complete_models=29,original_images=21,qualified_outgoing=physical,physical_records=len(physical),unique_physical_words=len({(x['module'],x['site']) for x in physical}),actual_root_check=pin(rootp),root_native_scratch_separate=True,author_chronology=pin(S/'chronology.json'),author_pointer_spacing_guard=dict(failed=pin(failed),corrected=pin(corrected),precision=pin(S/'scratch_checker_spacing_precision.json'),actual_failed_chunk='bbe8e7',actual_failed_exit=1,actual_corrected_chunk='7fba59',actual_corrected_exit=0,raw_stderr_file_persisted=False,source_compiler_variants=0),peer_scratch_reconstruction=pin(O/'scratch_reconstruction_proofs.json'),early_fields_and_binding_proof=pin(O/'early_proofs.json'),mandatory_peer_precision=pin(O/'semantic_precision.json'),reviewer_native_compiler_cache_Git_source_changes=0))
(O/'final_report.md').write_text('''Final GO for exact Scope138 map,unchanged. The literal Root scratch receipt5c3a7268df5ea0967dadeb7fd7057f9bf12626a1cdc623b0fc1d6f40291aa52a is pinned separately from author/peer claims. All53 author artifacts and recorded dependencies rehash;29 current complete models and21 original images/code envelopes agree.\n\nIndependent source/declaration/typed-member/lexical-scope reconstruction matches all5 scratch files and533 edits exactly,with exact inverse and every nonidentifier byte fixed. It distinguishes selected H.f10 from raw G.f10,nested rectangle fields from R geometry,retained r shadows and repeated g/h scopes. No Clang or native replay was used.\n\nAll138 meanings,84 numeric whole-field spans/14parents,15 complete physical tags and258CLI observations153selected+105retained are supported. Original136 and exact two coarse-storage additions remain separate.304-byte effect storage and12-byte backup-address storage are complete; GP.tab1byte/G.w8byte prefixes and all raw mixed/tail/policy/ABI holds remain intact.\n\nMandatory semantic precisions retain tilemap+14 as byte count without rewriting old global row,callbackvoid(s32),signed raw center rereads of declaredu16 dimensions,and availability as local visibility predicate only. Nullable/error/unchecked resource handles and original sequencing remain exact.\n\nAuthor pointer-spacing metadata parser failure bbe8e7/1 and corrected7fba59/0 are preserved through exact helper files+observation; no separate persisted raw stderr log or compiler variant is claimed. Root's actual scratch41731/0 remains distinct. Root owns production application/native/final ROM verification.\n''')
required=[O/'scratch_reconstruction_proofs.json',O/'early_proofs.json',O/'semantic_precision.json',O/'enclosing_proofs.json',S/'map.tsv',S/'map02.tsv',S/'whole_storage_closure02.json',S/'prior_global_reason_precision.json',S/'effective_semantic_limits.json',S/'field_spans02.json',S/'declaration_accounting02.json',S/'macro_and_tag_closure.json',S/'chronology.json',S/'scratch_checker_spacing_precision.json',S/'final_metadata.json',S/'inventory.tsv',S/'durable_requirements.json',rootp]
dump('durable_requirements.json',dict(status='MANDATORY_FINAL_SCOPE138_RECORDS',exact_copies=[pin(p) for p in required],full_reports=[pin(O/'final_report.md'),pin(S/'evidence.md')],requirements=['Exact effective138 map and original136 history/two-field closure; primary138 and15 associated tags counted separately.','Preserve all whole/prefix/raw span qualifications and peer semantic precision,including original global byte-count erratum.','Retain exactRoot receipt5c3a and533scratch/projection+independent inverse,author53inventory and source/ROM/native-reuse witnesses.','Carry actual author parser guard/correction history without pretending compiler/native or extra stderr file.','Root must recheck original/scratch bytes and apply only reviewed identifier spellings; application/native/ROM gate outcome remains Root-owned.']))
dump('final_verdict.json',dict(status='PASS',decision='GO_EXACT_SCOPE138_IDENTIFIER_ONLY_PATCH',map_sha256=expected['map02.tsv'],root_check_receipt_sha256=rh,original136_map_sha256=pin(S/'map.tsv')['sha256'],author_metadata_sha256=expected['final_metadata.json'],author_inventory_sha256=expected['inventory.tsv'],accepted_primary_bindings=138,associated_complete_tags=15,associated_forward_tags=0,owners=5,identifier_edits=533,fields=84,field_parents=14,CLI=258,selected_CLI=153,retained_CLI=105,fixes=0,drops=0,scratch=pin(O/'scratch_reconstruction_proofs.json'),enclosing=pin(O/'enclosing_proofs.json'),report=pin(O/'final_report.md'),requirements=pin(O/'durable_requirements.json'),production_applied_by_peer=False))
for n in ['final_verdict.json','enclosing_proofs.json','final_report.md','durable_requirements.json']:print(n,pin(O/n)['sha256'])
print('PASS53_AUTHOR_29MODELS_533IDENTIFIER_EDITS',len(physical),'physicalrecords')
