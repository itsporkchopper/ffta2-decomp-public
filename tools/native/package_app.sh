#!/bin/sh
# Bundle the native executable and SDL. The user's ROM is selected at launch.
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=${1:-build/native/mac-app}
name="FFTA2 Native"
binary=build/native/ffta2-native
plist=port/host/Info.plist
sdl_libdir=$(pkg-config --variable=libdir sdl3)
sdl_prefix=$(pkg-config --variable=prefix sdl3)
sdl=libSDL3.0.dylib
sdl_load="@executable_path/../Frameworks/$sdl"
sdl_id="@rpath/$sdl"
identity=${FFTA2_CODESIGN_IDENTITY:--}
notary_profile=${FFTA2_NOTARY_PROFILE:-}

linked_paths() {
  # Remove otool's metadata without splitting paths at spaces.
  listing=$(otool -arch arm64 -L "$1") || return
  printf '%s\n' "$listing" | awk '
    /^[[:space:]]/ {
      sub(/^[[:space:]]+/, "")
      sub(/ \(compatibility version [^)]*\)$/, "")
      print
    }'
}

minimum_macos() {
  metadata=$(otool -arch arm64 -l "$1") || return
  printf '%s\n' "$metadata" | awk '
    $1 == "cmd" {command = $2; macos = 0}
    command == "LC_BUILD_VERSION" && $1 == "platform" {
      macos = ($2 == "1" || tolower($2) == "macos")
    }
    (macos && $1 == "minos") || (command == "LC_VERSION_MIN_MACOSX" && $1 == "version") {
      print $2
      found = 1
      exit
    }
    END {exit !found}'
}

cancel_step() {
  step_signal=$1
  if [ -n "$step_pid" ]; then
    kill -TERM "$step_pid" 2>/dev/null || :
  fi
}

run_step() {
  step_pid=
  step_signal=
  trap 'cancel_step 129' HUP
  trap 'cancel_step 130' INT
  trap 'cancel_step 143' TERM
  # Wait in the shell so its traps run promptly. The child does not own the lock.
  "$@" 9<&- &
  step_pid=$!
  if [ -n "$step_signal" ]; then
    cancel_step "$step_signal"
  fi
  step_result=0
  wait "$step_pid" || step_result=$?
  finished_pid=$step_pid
  step_pid=
  trap - HUP INT TERM
  if [ -n "$step_signal" ]; then
    wait "$finished_pid" 2>/dev/null || :
    exit "$step_signal"
  fi
  return "$step_result"
}

if [ -n "$notary_profile" ] && [ "$identity" = - ]; then
  echo "FFTA2_NOTARY_PROFILE requires a Developer ID Application identity in FFTA2_CODESIGN_IDENTITY." >&2
  exit 2
fi
out=$(mkdir -p "$out" && cd "$out" && pwd)

# Keep the directory lock in the shell while signing, verifying and publishing.
exec 9<"$out"
python3 - "$out" 9<&9 <<'PY'
import fcntl
import sys

try:
    fcntl.flock(9, fcntl.LOCK_EX | fcntl.LOCK_NB)
except BlockingIOError:
    raise SystemExit(f"Another packaging process is using {sys.argv[1]}.") from None
except OSError as error:
    raise SystemExit(f"Could not lock package output {sys.argv[1]}: {error.strerror}") from None
PY

for artifact in "$out/$name.app" "$out/$name.zip"; do
  if [ -e "$artifact" ] || [ -L "$artifact" ]; then
    echo "Package output already exists in $out. Choose a new output directory." >&2
    exit 2
  fi
done

stage=$(mktemp -d "$out/.ffta2-app.XXXXXX")
trap 'rm -rf "$stage"' EXIT
app="$stage/$name.app"
contents="$app/Contents"
mkdir -p "$contents/MacOS" "$contents/Frameworks" "$contents/Resources"
exe="$contents/MacOS/ffta2-native"
library="$contents/Frameworks/$sdl"
run_step install -m 755 "$binary" "$exe"
run_step cp -L "$sdl_libdir/$sdl" "$library"
cp "$plist" "$contents/Info.plist"
cp "$sdl_prefix/LICENSE.txt" "$contents/Resources/LICENSE.SDL3.txt"
cp port/LICENSE.khdays-port "$contents/Resources/"
cp port/THIRD_PARTY.md "$contents/Resources/"

plutil -lint "$contents/Info.plist"
for image in "$exe" "$library"; do
  lipo "$image" -verify_arch arm64
  archs=$(lipo -archs "$image")
  if [ "$archs" != arm64 ]; then
    run_step lipo "$image" -thin arm64 -output "$image.arm64"
    mv "$image.arm64" "$image"
  fi
done
chmod 755 "$exe"

dependencies=$(linked_paths "$exe")
if ! old_sdl=$(printf '%s\n' "$dependencies" | awk '
    /\/libSDL3\.0\.dylib$/ {path=$0; count++}
    END {if (count != 1) exit 1; print path}'); then
  echo "Expected exactly one SDL dependency in $binary." >&2
  exit 2
fi
if [ "$old_sdl" != "$sdl_load" ]; then
  install_name_tool -change "$old_sdl" "$sdl_load" "$exe"
fi
install_name_tool -id "$sdl_id" "$library"
load_commands=$(otool -arch arm64 -l "$exe")
printf '%s\n' "$load_commands" | awk '
  /cmd LC_RPATH$/ {read_path=1; next}
  read_path && /^[[:space:]]+path / {
    sub(/^[[:space:]]+path /, "")
    sub(/ \(offset [0-9]+\)$/, "")
    print
    read_path=0
  }' |
while IFS= read -r path; do
  install_name_tool -delete_rpath "$path" "$exe"
done
minimums=$(plutil -extract LSMinimumSystemVersion raw -expect string "$contents/Info.plist")
for image in "$exe" "$library"; do
  dependencies=$(linked_paths "$image")
  expected=$sdl_load
  library_id=0
  if [ "$image" = "$library" ]; then
    expected=$sdl_id
    library_id=1
  fi
  if ! printf '%s\n' "$dependencies" | awk -v expected="$expected" -v library_id="$library_id" '
    $0 == expected && (!library_id || NR == 1) {matched++; next}
    NF && $0 !~ /^\/(usr\/lib|System\/Library)\// {failed=1}
    END {exit (failed || matched != 1)}'; then
    echo "Unexpected dylib linkage in $image. Expected $expected and system libraries." >&2
    exit 2
  fi
  if ! image_minimum=$(minimum_macos "$image"); then
    echo "No minimum macOS version for arm64 in $image." >&2
    exit 2
  fi
  minimums="$minimums
$image_minimum"
done
# Keep the configured floor and raise it when either packaged image requires it.
minimum=$(printf '%s\n' "$minimums" | LC_ALL=C sort -t. -k1,1n -k2,2n -k3,3n | tail -n 1)
plutil -replace LSMinimumSystemVersion -string "$minimum" "$contents/Info.plist"
if [ "$identity" = - ]; then
  run_step codesign --force --sign - --timestamp=none "$library"
  run_step codesign --force --sign - --timestamp=none "$app"
else
  run_step codesign --force --sign "$identity" --timestamp "$library"
  run_step codesign --force --sign "$identity" --timestamp --options runtime "$app"
fi
run_step codesign --verify --deep --strict "$app"
archive="$stage/$name.zip"
run_step ditto -c -k --sequesterRsrc --keepParent "$app" "$archive"
if [ -n "$notary_profile" ]; then
  # Apple's Developer ID intermediate and Application certificate extensions.
  requirement='anchor apple generic and certificate 1[field.1.2.840.113635.100.6.2.6] exists and certificate leaf[field.1.2.840.113635.100.6.1.13] exists'
  if ! run_step codesign --verify --strict -R="$requirement" "$app"; then
    echo "The app must be signed with a Developer ID Application identity before upload." >&2
    exit 2
  fi
  result="$stage/notary.json"
  submit_status=0
  run_step xcrun notarytool submit "$archive" --keychain-profile "$notary_profile" --wait \
    --output-format json > "$result" || submit_status=$?
  cat "$result" >&2
  if [ "$submit_status" -ne 0 ]; then
    exit "$submit_status"
  fi
  if [ "$(plutil -extract status raw -expect string "$result")" != Accepted ]; then
    echo "Apple did not accept the archive for notarization." >&2
    exit 1
  fi
  run_step xcrun stapler staple "$app"
  rm "$archive"
  run_step ditto -c -k --sequesterRsrc --keepParent "$app" "$archive"
fi

# Verify the app from the final ZIP before publishing either artifact.
unpacked="$stage/unpacked"
run_step ditto -x -k "$archive" "$unpacked"
extracted_app="$unpacked/$name.app"
run_step codesign --verify --deep --strict "$extracted_app"
if [ -n "$notary_profile" ]; then
  run_step xcrun stapler validate "$extracted_app"
  run_step syspolicy_check distribution "$extracted_app"
fi
# Publish only to vacant names, including paths created since the initial check.
python3 - "$app" "$archive" "$out" <<'PY'
import ctypes
import os
import sys
from pathlib import Path

RENAME_EXCL = 0x00000004  # Darwin sys/stdio.h
rename = ctypes.CDLL(None, use_errno=True).renamex_np
rename.argtypes = (ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint)
rename.restype = ctypes.c_int


def publish(source, destination):
    if rename(os.fsencode(source), os.fsencode(destination), RENAME_EXCL) != 0:
        error = ctypes.get_errno()
        raise OSError(error, os.strerror(error), str(destination))


app, archive, output = map(Path, sys.argv[1:])
output_app = output / app.name
app_identity = app.lstat()
try:
    publish(app, output_app)
    try:
        publish(archive, output / archive.name)
    except OSError:
        try:
            if os.path.samestat(app_identity, output_app.lstat()):
                publish(output_app, app)
        except OSError as error:
            print(f"Could not roll back {output_app}: {error}", file=sys.stderr)
        raise
except OSError as error:
    sys.exit(f"Could not publish package: {error}")
PY
printf '%s\n' "$out/$name.app" "$out/$name.zip"
