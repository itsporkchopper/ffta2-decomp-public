# Mandatory UIExtra01 review clarification

The frozen author table and evidence remain unchanged. All41 first-four-column tuples are approved. Apply the reviewed table’s corrected fifth column for `func_020b3208` / `UiList_DrawItems`.

The original reason and evidence lines312/326 call child byte+0x36 a “drawn-cell byte”. Read this as a processed intersecting-cell count, including callbacks returning0; it does not establish successful drawing. The complete source increments it before the callback-zero path skips the renderer and x step. Original ARM at020b334c calls the callback;020b3350/54 branches on its result;020b3358..64 increments the same byte and skips to020b341c. The nonzero branch also increments it at020b33ec..f8. Register r5 points to child+0x36 at020b32e4.

Visible-column byte+0x35 is separate: the original producer020b0e4c copies definition+0x12 into it, and020b397c reads it. No source, prototype, field name, expression, layout, control flow or ABI change is authorized. Keep this clarification with any durable copy of the frozen evidence/report. Exact old/new row hashes and primary source/ROM words are in `ui_extra_01_independent_errata.json`.
