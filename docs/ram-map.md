# RAM map

Game-state variables with the evidence that established them.
`tools/ram_map.json` mirrors this table for `play.py peek`.

| Name | Address | Len | Evidence |
|---|---|---|---|
| main_loop_frames | 0x02126000 | 4 | Incremented once per iteration of the main loop in `main` (0x02000bdc); observed 0x0b at frame 60 and 0x24 at frame 120 headlessly. |
