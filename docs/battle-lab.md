# Battle Lab

Battle Lab runs the verified USA ROM in the headless player and explains an
observed AI attack. The default report follows the first enemy attack in the
opening battle. It includes the AI program and its executed branches, candidate
scores in ranking order, actual position checks, and the queued action. The
resolution shows the battle calculation function results, hit roll, HP writes,
and the law hook result.

## Run

Build the headless player with CMake 3.18 or newer and the repository's
melonDS 1.1 checkout under `extern/melonDS`.

```sh
cmake -S tools/headless -B build/battle-lab/headless -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/battle-lab/headless --target ffta2-play
export FFTA2_PLAYER="$PWD/build/battle-lab/headless/ffta2-play"
python3 tools/battle_lab.py --rom baserom.nds
```

The first run replays from boot. Add `--save-start build/battle-start.state`
to save the starting checkpoint and `--from-state build/battle-start.state`
to reuse it. The tool verifies the movie's frame numbers and sampled RAM
against the recorded checkpoints. It uses a temporary cartridge save.

Use `--turn 2` for the second enemy attack, `--side any --all` for all
observed AI attacks, or `--json` to export the full candidate rankings,
native call IDs and effect records. Move-only turns are outside the report.
The quest demo uses the recorded law-test setup, which changes the active law
index to 24 before the guest's attack.

```sh
python3 tools/battle_lab.py --rom baserom.nds --movie quest --side guest
```

## Reading the trace

- Candidate hit chances and values are AI estimates. Position check results
  report what the selection code returned after trying to find a feasible
  target and origin. The queued tile and the calculator's target context can differ,
  for example in an area attack or a recoil calculation.
- VM branch offsets are relative to the program start. Native IDs, ability
  IDs, and script function IDs are the game's own IDs.
- The hit gate is the final pass or fail from the calculation. The RNG roll
  appears only when the game called its percent-chance routine for that gate.
  The global RNG state is sampled when the AI program starts. The hit
  roll shows the actual draw, which can come from a unit-specific stream.
  A law verdict describes an observed law hook for that effect.
- This first version covers the two bundled movies, the normal battle command
  resolver, and the observed selector and calculation paths. JSON retains
  empty effect calls for inspection. The text view shows completed effects.

For the evidence behind the probe sites and record fields, see
[battle AI scripts](research/battle-ai-scripts.md),
[battle calculation scripts](research/spcalc.md), and
[law checks](mechanics/law.md).
