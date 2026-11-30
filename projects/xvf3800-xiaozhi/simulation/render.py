from functools import partial
from html import escape
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import json
import os
import subprocess
import sys
import threading

stage, wifi, images = map(Path, sys.argv[1:])
(stage / "index.html").write_bytes((wifi / "assets/wifi_configuration.html").read_bytes())
log = (stage / "serial.log").read_text()
(stage / "serial.html").write_text(
    '<!doctype html><meta charset="utf-8"><title>XiaoZhi serial simulation</title>'
    '<style>body{background:#101920;color:#e7f6f3;margin:38px}'
    'h1{font:600 26px system-ui}pre{font:18px/1.5 monospace}</style>'
    f'<h1>reSpeaker XVF3800 · XiaoZhi state machine</h1><pre>{escape(log)}</pre>'
)


class Portal(SimpleHTTPRequestHandler):
    def do_GET(self):
        responses = {
            "/scan": {
                "support_5g": False,
                "aps": [{"ssid": "Studio Wi-Fi", "rssi": -42, "authmode": 3}],
            },
            "/advanced/config": {"show_ota_config": False, "show_sleep_config": False},
            "/saved/list": [],
        }
        if self.path not in responses:
            return super().do_GET()
        data = json.dumps(responses[self.path]).encode()
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(data)


with ThreadingHTTPServer(("127.0.0.1", 0), partial(Portal, directory=stage)) as server:
    threading.Thread(target=server.serve_forever, daemon=True).start()
    chromium = [
        os.environ.get("CHROMIUM", "chromium"), "--headless", "--no-sandbox",
        "--disable-dev-shm-usage", "--hide-scrollbars", "--virtual-time-budget=2500",
    ]
    origin = f"http://127.0.0.1:{server.server_port}"
    dom = subprocess.check_output([*chromium, "--dump-dom", origin], text=True)
    if "Studio Wi-Fi (-42 dBm)" not in dom:
        raise RuntimeError("The provisioning page did not render the simulated network")
    print("Provisioning page rendered the network returned by /scan", flush=True)
    for path, name, geometry in [
        ("/", "cover.png", "768,600"),
        ("/serial.html", "voice-states.png", "1080,900"),
    ]:
        subprocess.run(
            [
                *chromium,
                f"--window-size={geometry}", f"--screenshot={images / name}",
                f"{origin}{path}",
            ],
            check=True,
        )
    server.shutdown()
