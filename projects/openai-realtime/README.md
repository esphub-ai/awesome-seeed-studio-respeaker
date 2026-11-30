# reSpeaker Lite OpenAI Realtime

Upstream MIT firmware by OpenAI, ported from Sean-Der's reSpeaker Lite fork at
`9185b2058941c9cc1d5f6bc3e70e5cc2f23a2763`. See [upstream license](LICENSE.upstream).

Use the reSpeaker Lite's I²S firmware and configure Wi-Fi in the EspHub Bootloader
before installing the app. Attach a speaker to the reSpeaker Lite. On first boot,
open the device IP printed in the USB Serial/JTAG log and enter an OpenAI API key on a
trusted local network. The setup page uses HTTP and closes after saving the key
in NVS. The app synchronizes its clock and connects to OpenAI over HTTPS with
certificate validation.
An HTTP 401 from OpenAI clears the rejected key and reopens setup after a restart.

## Simulation

Run `./simulation/capture.sh` with Bash, curl, git, Python 3, a C++ compiler and Chromium.
The harness boots the firmware entry point and patched upstream startup on the
host, supplies simulated ESP-IDF and EspHub calls, and exercises the firmware's
actual configuration handlers. It checks the invalid-key response, successful
save and subsequent startup with a saved key. Chromium captures the HTML served
by the firmware handler. See [startup log](simulation/startup.log).

Wi-Fi, SNTP, NVS, and the I²S/Opus and WebRTC boundaries are simulated. A physical
board with a valid OpenAI API key is needed to verify the XMOS audio path and
live WebRTC conversation.
