#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
for rule in optimize_abilities optimize_training job_ability_swap battle_banner auction_prizes \
  shorter_dispatches dispatch_lead targeting_guards quest_offers restore_target_cursor \
  snap_battle_cursor face_nearest shop_top_up battle_animation_speed fast_text \
  cutscene_skip remember_cursor enemy_target_cycle remember_party_unit deployment_cycle find_training_gear; do
  clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/compat -Iport/host -Ibuild/native/gen \
    -o "$out/${rule}_test" "port/tests/${rule}_test.c" "port/runtime/${rule}.c"
  "$out/${rule}_test"
done
