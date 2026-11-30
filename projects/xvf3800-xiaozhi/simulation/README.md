# Headless simulation

From the repository root, run `projects/xvf3800-xiaozhi/simulation/capture.sh` with Bash, Git, curl, a C++17 compiler, Python 3 and Chromium. The script verifies the same two upstream archives as the firmware build, applies the port patches and compiles the original XiaoZhi state machine, board button callbacks and chat handlers on the host.

The scripted inputs cover short- and long-press provisioning, activation, transport failure and recovery, listening, speaking and returning to idle. The last assertion confirms that provisioning rejects a direct transition to speaking. `serial.log` contains the upstream state machine's output. The cover is Chromium rendering the original esp-wifi-connect provisioning page with simulated scan and saved-network responses.

Host adapters supply scripted button, network and transport events. ESP32-S3, electrical GPIO, XMOS I²C/I²S, network association, cloud activation and live audio are outside this simulation.

## Upstream

Seeed's [reSpeaker XiaoZhi firmware](https://github.com/Seeed-Projects/reSpeaker_xiaozhi_2.4/tree/0e6872a2bed01b0eecfe7ed18be6c8108fae70e8) and [esp-wifi-connect](https://github.com/78/esp-wifi-connect/tree/c24b97c194e6b4a1d7be0237b3c28980661cac1e) retain their upstream MIT license and attribution.
