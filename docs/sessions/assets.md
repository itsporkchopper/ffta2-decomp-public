# assets (agent/assets)

Owns: the file layer and asset extraction. Branch based on
agent/codex-source-quality 939f1b626; nothing landed yet.

Done (committed on agent/assets):
- tools/ffta2fs.py: NitroFS, pc.idx/pc.bin, idx/pak, LZ8/RL8, names,
  `check`. vm and types import it from this worktree (msg 2026-11-28).
- tools/ffta2audio.py: strm parser, IMA decoder (identical to the matched
  C on all 16 streams, `crosscheck`), WAV with smpl loop.
- tools/ffta2text.py: message tables (JD/ev_msg/JH), decoder; 0 unknown.
- tools/extract_assets.py: SHA-1-gated pipeline to build/assets.
- docs/formats/{README,archive,compression,text,audio}.md.
- tests: tools/tests/test_{ffta2fs,ffta2audio,ffta2text,extract_assets}.py.

Acceptance (USA ROM):
- `ffta2fs.py check`: 1024 buckets (286 empty, 364 one-file, 374 lists
  with 921 sub-entries), 1285 files tile pc.bin with no gaps; 38 idx/pak
  pairs, 12213 records (11820 type 0, 393 type 7); 0 compressed at the
  container level.
- `ffta2text.py stats`: 132792 messages, unknown 0.
- `ffta2audio.py wav`: 16/16 streams, 0 failures.

Open:
- Names: pc.idx has 10-bit hashes; names are candidates except idx/pak
  pairs confirmed by layout. 147 of 1285 files have no candidate.
- master/effect_file.bin layout (loaded at boot) not derived.
- Glyphs 0x36-0x66, 0x71-0xa8: meanings from the ROM character list only.
- Next: sprite/SBN, map and font format docs from their loaders.
