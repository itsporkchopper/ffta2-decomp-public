# OV011 unit sort comparators

Two callbacks now have reviewed names. The assigned-number comparator
subtracts the right operand's byte from the left operand's byte.
The growth-stage comparator orders the stage descending and calls
the assigned-number comparator on ties.
[Reviewed names and remaining keys](ov011_unit_sort_functions_01_reviewed.tsv)
[Independent review](ov011_unit_sort_functions_01_report.md)

The actual Unit_AssignNumber writer and the corresponding main
comparator establish the assigned-number role. The historical drop
row remains in the ledger beside the new acceptance. Eleven other
callback keys still lack established meanings.
[Historical resolution](ov011_unit_sort_functions_01_historical_resolution_verdict.json)

All fourteen affected C source files matched natively after the
two function-file moves.
[Native verification](ov011_unit_sort_functions_01_native_receipt.json)
[Evidence archive](ov011_unit_sort_functions_01_archive.json)
