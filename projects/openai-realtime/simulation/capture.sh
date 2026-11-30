#!/usr/bin/env bash
set -euo pipefail

project="$(cd "$(dirname "$0")/.." && pwd)"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
cd "$work"

curl -fsSL https://codeload.github.com/Sean-Der/realtimeai-embedded-respeaker-lite/tar.gz/9185b2058941c9cc1d5f6bc3e70e5cc2f23a2763 -o upstream.tar.gz
echo '1ed2cb15ec4b2674e7643401e93f64339b993233084e10531e7a08a9f4732e9f  upstream.tar.gz' | sha256sum -c
tar -xf upstream.tar.gz --strip-components=1
git apply --no-index --whitespace=nowarn "$project/realtime/esphub.patch"

mkdir -p include/freertos
for header in eh_agent.h esp_event.h esp_http_server.h esp_log.h esp_netif.h esp_netif_sntp.h esp_system.h freertos/FreeRTOS.h freertos/task.h nvs.h peer.h; do
    ln -s "$project/simulation/idf-stubs.h" "include/$header"
done
cp "$project/realtime/index.html" index.html
cat > page.S <<'ASM'
.section .rodata
.global _binary_index_html_start, _binary_index_html_end
_binary_index_html_start:
.incbin "index.html"
.byte 0
_binary_index_html_end:
.section .note.GNU-stack,"",@progbits
ASM
g++ -std=c++20 -Wall -Wextra -Werror -Iinclude -I"$project/realtime" \
    -Dapp_main=respeaker_realtime_main -c src/main.cpp -o upstream.o
g++ -std=c++20 -Wall -Wextra -Werror -Iinclude -I"$project/realtime" \
    "$project/main.cpp" "$project/realtime/setup.cpp" "$project/simulation/host.cpp" \
    upstream.o page.S -o simulate
./simulate "$work/setup.html" | tee "$project/simulation/startup.log"
"${CHROMIUM:-chromium}" --headless --no-sandbox --disable-gpu --hide-scrollbars \
    --user-data-dir="$work/browser" --window-size=1000,650 \
    --screenshot="$project/images/cover.png" "file://$work/setup.html" 2> "$work/chromium.log" \
    || { cat "$work/chromium.log" >&2; exit 1; }

python3 - "$project/simulation/startup.log" <<'PY'
from html import escape
from pathlib import Path
import sys

log = escape(Path(sys.argv[1]).read_text())
Path("startup.html").write_text(f"""<!doctype html>
<html lang="en">
<meta charset="utf-8">
<title>reSpeaker Lite host simulation</title>
<style>
  body {{ background: #111915; color: #e6efe9; padding: 32px; font: 18px system-ui; }}
  h1 {{ font-size: 23px; margin: 0 0 22px; }}
  pre {{ background: #192620; border: 1px solid #3b5548; border-radius: 12px;
        padding: 20px; font: 15px/1.48 monospace; }}
</style>
<h1>reSpeaker Lite startup · host simulation</h1>
<pre>{log}</pre>
</html>
""", encoding="utf-8")
PY
"${CHROMIUM:-chromium}" --headless --no-sandbox --disable-gpu --hide-scrollbars \
    --user-data-dir="$work/browser" --window-size=1000,760 \
    --screenshot="$project/images/startup.png" "file://$work/startup.html" 2> "$work/chromium.log" \
    || { cat "$work/chromium.log" >&2; exit 1; }
