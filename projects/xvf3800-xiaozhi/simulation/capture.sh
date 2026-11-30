#!/usr/bin/env bash
set -euo pipefail
project="$(cd "$(dirname "$0")/.." && pwd)"
stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT

# Optional local copies of the exact archives allow offline reproduction.
if [ "$#" -eq 2 ]; then
    cp "$1" "$stage/xiaozhi.tar.gz"
    cp "$2" "$stage/wifi.tar.gz"
else
    curl -fsSL https://codeload.github.com/Seeed-Projects/reSpeaker_xiaozhi_2.4/tar.gz/0e6872a2bed01b0eecfe7ed18be6c8108fae70e8 -o "$stage/xiaozhi.tar.gz"
    curl -fsSL https://codeload.github.com/78/esp-wifi-connect/tar.gz/c24b97c194e6b4a1d7be0237b3c28980661cac1e -o "$stage/wifi.tar.gz"
fi
(
    cd "$stage"
    sha256sum -c <<'HASHES'
cba16a4dd955a85208b3b34da8144f59dedc45230614f9f14d671731dfbea0a7  xiaozhi.tar.gz
a3fc7d2f4e33b31a56daa4ccfb5b87e69753421ad5eb07817933f788fa76c33e  wifi.tar.gz
HASHES
)
mkdir "$stage/xiaozhi" "$stage/wifi"
tar -xzf "$stage/xiaozhi.tar.gz" -C "$stage/xiaozhi" --strip-components=1
tar -xzf "$stage/wifi.tar.gz" -C "$stage/wifi" --strip-components=1
git -C "$stage/xiaozhi" apply --no-index "$project/esphub.patch"
git -C "$stage/wifi" apply --no-index "$project/wifi-esphub.patch"

python3 "$project/simulation/extract.py" "$stage/xiaozhi" "$stage"
c++ -std=c++17 -pthread -I"$stage" -I"$project/simulation" -I"$stage/xiaozhi/main" \
    "$project/simulation/capture.cpp" "$stage/xiaozhi/main/device_state_machine.cc" \
    -o "$stage/state-machine"
"$stage/state-machine" | tee "$project/simulation/serial.log" "$stage/serial.log"
python3 "$project/simulation/render.py" "$stage" "$stage/wifi" "$project/images"
