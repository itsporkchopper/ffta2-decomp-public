# OV011 menu sprite lifecycle

Nine reviewed names cover heap allocation, context creation and
destruction tasks, their scheduling wrappers, two context presence
tests, the resource request queue, and the animation manager
accessor. Destruction marks two child tasks for removal before the
existing resource and context cleanup sequence.
[Reviewed names](ov011_menu_sprite_lifecycle_01_reviewed.tsv)
[Independent review](ov011_menu_sprite_lifecycle_01_report.md)

The queue predicate reads the request-list head at offset 0x3dd0.
The manager initializer clears 0x5fcc bytes while its private C
view spans 0x5fc8 bytes. The final four cleared bytes remain
unclassified. The existing callback return forwarding is preserved.
[Manager extent evidence](ov011_menu_sprite_lifecycle_01_author_b1_manager_clear_span_precision.json)
[Evidence archive](ov011_menu_sprite_lifecycle_01_archive.json)
