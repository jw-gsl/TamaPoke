#!/usr/bin/env bash
# Build a LittleFS image of the TamaPoke sprite pack for the 1.75C
# (boards/175c/partitions.csv "storage" partition).
#
# Packs every species that has a sprite in tools/sdcard/mons (gen 1 + gen 3 and
# the three gen-2 relatives, real National Dex numbers), normal AND shiny, plus
# thumbs.bin. ~26 MB; the partition holds ~30 MB. The gen 2 archive lives in
# tools/sdcard_gen2/ and is deliberately not included.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="${ROOT}/tools/sdcard/mons"
STAGING="${ROOT}/tools/build/spritefs_staging"
OUT="${1:-${ROOT}/tools/build/storage.littlefs.bin}"
# Read the "storage" partition size straight from boards/175c/partitions.csv
PARTS_CSV="${ROOT}/boards/175c/partitions.csv"
IMG_SIZE=$(awk -F, '!/^#/ { gsub(/[ \t]/, ""); if ($1 == "storage") print $5 }' "$PARTS_CSV")
[[ -n "$IMG_SIZE" ]] || { echo "No storage partition in $PARTS_CSV" >&2; exit 1; }
IMG_SIZE=$((IMG_SIZE))
BLOCK=4096
PAGE=256

MKLITTLEFS="${MKLITTLEFS:-}"
if [[ -z "${MKLITTLEFS}" ]]; then
  # Prefer the binary that ships with the Arduino ESP32 core
  for c in \
    "${HOME}/.arduino15/packages/esp32/tools/mklittlefs/"*/mklittlefs \
    "$(command -v mklittlefs || true)"; do
    if [[ -x "$c" ]]; then MKLITTLEFS="$c"; break; fi
  done
fi
if [[ -z "${MKLITTLEFS}" || ! -x "${MKLITTLEFS}" ]]; then
  echo "mklittlefs not found. Install the Arduino ESP32 core or set MKLITTLEFS=" >&2
  exit 1
fi

if [[ ! -d "$SRC" ]]; then
  echo "Sprite pack not found at $SRC" >&2
  echo "Generate it with: python3 tools/pack_pmd.py && python3 tools/make_thumbs.py" >&2
  exit 1
fi

rm -rf "$STAGING"
mkdir -p "$STAGING/mons" "$(dirname "$OUT")"

# Every p/ps file present (dex 1..386); a species without a file is simply absent.
copied=0
missing=0
for n in $(seq 1 386); do
  for pre in p ps; do
    f=$(printf "%s%03d.bin" "$pre" "$n")
    if [[ -f "$SRC/$f" ]]; then
      cp -f "$SRC/$f" "$STAGING/mons/$f"
      copied=$((copied + 1))
    fi
  done
done
if [[ -f "$SRC/thumbs.bin" ]]; then
  cp -f "$SRC/thumbs.bin" "$STAGING/mons/thumbs.bin"
else
  echo "warning: thumbs.bin missing (gallery will have no thumbnails)" >&2
fi

bytes=$(find "$STAGING" -type f -exec wc -c {} + | awk '$2 != "total" {s += $1} END {print s}')
echo "Staging ${copied} sprite files + thumbs, ${bytes} bytes raw (limit ${IMG_SIZE})"
if (( bytes >= IMG_SIZE )); then
  echo "Pack is larger than the LittleFS partition" >&2
  exit 1
fi
if (( missing > 0 )); then
  echo "Refusing to build an incomplete image ($missing missing)" >&2
  exit 1
fi

# -a includes files that would otherwise be skipped; -s is the partition size.
"${MKLITTLEFS}" -c "$STAGING" -b "$BLOCK" -p "$PAGE" -s "$IMG_SIZE" "$OUT"
ls -l "$OUT"
echo "Wrote $OUT"
echo "Flash with: tools/flash_175c.sh --port /dev/ttyACM0 --fs-only"
