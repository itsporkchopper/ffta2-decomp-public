#!/bin/sh
# Exercise opt-in rules through the rewritten game's battle and sale entry points.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
objects=build/native/obj/src/main
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/gameplay_qol_test" port/tests/gameplay_qol_test.c port/runtime/gameplay_qol.c port/runtime/item_sale_rules.c \
  "$objects/Battle_CompareUnitOrderRecords.o" "$objects/Battle_IsUnitOrderEntryReady.o" \
  "$objects/Battle_UsesAutomaticUnitCommandInput.o" "$objects/ItemMenu_CheckSale.o" \
  "$objects/Unit_IsEligibleForCommandLoopSelection.o" \
  "$objects/ItemMenu_CanSellItem.o" "$objects/ItemData_GetRecord.o"
"$out/gameplay_qol_test"
