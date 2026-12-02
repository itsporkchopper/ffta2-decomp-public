# Audio

Reader and decoder: `tools/ffta2audio.py` (`info`, `wav OUTDIR`,
`crosscheck`).

## Streamed music: strm/bgmNN.bin

16 NitroFS files, played by `AudioStream_PlayFile`
(src/main/AudioStreamRuntime.c:462-516) with the path
`EventAudio_PlayStream` builds from `gBgmStreamPathFmt`
(`strm/bgm%02d.bin`, src/main/EventAudio_PlayStream.c:13). The file is read straight from NitroFS, not through
pc.bin (AudioStreamRuntime.c:499).

### Header

`AudioStream_ReadHeader` (src/main/AudioStreamRuntime.c:372-417) reads
0x10 bytes, then 0xc, then `count * 8`:

| offset | size | field | evidence |
|---|---|---|---|
| 0x00 | 4 | "RIFF" (not checked) | AudioStreamRuntime.c:380 |
| 0x04 | 4 | file size | AudioStreamRuntime.c:384-386, :166-168 (data size) |
| 0x08 | 4 | codec tag "IMA " (0x20414d49): sets the read chunk to 0x400 | AudioStreamRuntime.c:387-389 |
| 0x0c | 4 | sample rate in Hz: SND timer = 0xffb0ff / rate | AudioStreamRuntime.c:504, :510-511 |
| 0x10 | 2 | id of the loop-start marker | AudioStreamRuntime.c:399-402 |
| 0x12 | 2 | id of the loop-end marker | AudioStreamRuntime.c:399, :403-405 |
| 0x14 | 4 | not read | |
| 0x18 | 1 | kind: 0 no loop, 1 loop by markers, 2 nothing copied to the ring | AudioStreamRuntime.c:175-212 |
| 0x19 | 1 | not read | |
| 0x1a | 2 | marker count | AudioStreamRuntime.c:382 |
| 0x1c + 8*i | 8 | marker: u16 id, u16 (not read), u32 sample position | AudioStreamRuntime.c:382, :395-405 |

The sample position is taken as `((w << 1) & ~0x80000001) / 2`
(AudioStreamRuntime.c:396, :412, :415), that is bits 0-29 of `w`. Without a matching
marker the loop is 0 to 0x7ffffffe (AudioStreamRuntime.c:409-410).

Sample data starts at `0x1c + 8*count` (AudioStreamRuntime.c:165) and is
`size - 0x1c - 8*count` bytes long (AudioStreamRuntime.c:384-386).

All 16 USA streams: 32728 Hz, kind 1, 2 markers (ids 1 and 2 match the
header ids), data at 0x2c, a multiple of 0x100 bytes
(`python3 tools/ffta2audio.py info`).

### Block layout and channels

`AudioStream_ReadDecodeChunk` (src/main/AudioStreamRuntime.c:103-119)
reads up to 0x400 bytes and `AudioStream_DecodeStereoImaChunk`
(src/main/AudioStream_DecodeStereoImaChunk.c:5-18) decodes it as 4 blocks
of 0x100 bytes: bytes 0x00-0x7f give 256 samples for decoder 0, bytes
0x80-0xff 256 samples for decoder 1 (.c:10-14). Decoder 0's output
(buffer + 0x2c80, AudioStreamRuntime.c:117) is copied to the ring at +0x1480
(AudioStreamRuntime.c:148, :163, :207), which plays on SND channel 0 with pan 0x7f,
right (AudioStreamRuntime.c:511). Decoder 1's output (+0x2480) goes to +0x480 and
channel 1, pan 0, left (AudioStreamRuntime.c:510). Both channels are 16-bit PCM. The meaning of
`SND_SetupChannelPcm`'s arguments (channel, format, data, ..., timer, pan)
is the NITRO SDK signature, not derived from matched source; left/right
rests on that.

When the data ends the stream seeks back to the data start and resets
both decoders (AudioStreamRuntime.c:164-172). A short last read still decodes 4
blocks, the tail from stale buffer bytes; the USA streams end on block
boundaries, so `decode` decodes whole blocks only.

### Decoder

`AudioStream_DecodeImaSamples`
(src/main/AudioStream_DecodeImaSamples.c:25-86), state per channel =
(predictor, step index), both 0 at start (AudioStreamRuntime.c:95-98):

- Nibble order: high nibble first, then low (.c:25-31).
- Index: `index += gAudioStreamImaIndexTable[nibble]`, clamped to 0..88
  (.c:34-40). The table (0x0211964c) is the standard IMA one:
  -1, -1, -1, -1, 2, 4, 6, 8, repeated.
- Step: `gAudioStreamImaStepTable` (0x0211968c, 89 s32) is the standard
  IMA step table times 256. The predictor is kept times 256 too.
- Delta: `step >> 3`, plus `step` for bit 2, `step >> 1` for bit 1,
  `step >> 2` for bit 0; bit 3 subtracts (.c:41-55). With the x256
  scale this keeps fractional bits that integer IMA rounds away, so the
  output is not bit-identical to a standard IMA decoder.
- Clamp the predictor to -0x800000..0x7fff00 (.c:56-61).
- The step for the next sample is read after the index update (.c:62).
- Output `(predictor + 0x80) / 256`, C division, truncating toward zero
  (.c:63).

### Looping (kind 1)

`AudioStream_RefillBuffer` (src/main/AudioStreamRuntime.c:129-282)
works in chunks of 0x400 samples. Before decoding the chunk that holds the
loop start it saves both decoder states, the remaining byte count and the
file position (AudioStreamRuntime.c:179-189). When the decoded position passes the loop end
it copies up to `loop_end & 0x3ff` samples, restores the saved states and
file position, and continues from `loop_start & 0x3ff` within the
re-decoded chunk (AudioStreamRuntime.c:214-249). Because the states are saved at the start of
the chunk being re-decoded, the samples after a loop equal the first pass
exactly; the WAV writer stores the loop as a `smpl` chunk (start, end - 1)
over one pass of the data.

### Verification

`python3 tools/ffta2audio.py crosscheck` compiles the matched
`AudioStream_DecodeImaSamples.c` for the host with clang, feeds it every
stream with the ROM's tables, and compares with the Python decoder:
16 of 16 identical. `python3 tools/ffta2audio.py wav build/assets/audio`
decodes all 16 without error (about 24 s).

## Sound archives (SDAT)

137 pc.bin files start with "SDAT" (extract manifest, `format`), and so
do the non-empty entries of `sound/event/event_midi.pak` (38) and
`event_se.pak` (41). The code opens `sound/common/%s.sdat` and those pak
entries through FileEntry (src/main/SndPlayer.c:184) and hands
them to the NITRO-System sound library (`SndPlayer_LoadFileEntry`,
src/main/SndPlayer.c:123; `NNSi_SndArcLoadSeq`,
`NnsSndArc_StartSequence`). SDAT is the standard Nitro sound archive
format and is not re-derived here; the extractor writes those files as
they are.
