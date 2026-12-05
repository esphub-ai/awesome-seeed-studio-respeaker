# awesome-seeed-studio-respeaker

EspHub projects and firmware examples for the **Seeed Studio reSpeaker** series (`seeed-studio/respeaker-flex-circular-4-xiao-esp32-s3`, `seeed-studio/respeaker-flex-linear-4-xiao-esp32-s3`, `seeed-studio/respeaker-lite-xiao-esp32-s3`, `seeed-studio/respeaker-xvf3800-44-mm-xiao-esp32-s3-plus`, `seeed-studio/respeaker-xvf3800-xiao-esp32-s3`).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [Seeed Studio reSpeaker Flex Circular-4 + XIAO ESP32-S3](https://esphub.ai/boards/seeed-studio/respeaker-flex-circular-4-xiao-esp32-s3) · [Seeed Studio reSpeaker Flex Linear-4 + XIAO ESP32-S3](https://esphub.ai/boards/seeed-studio/respeaker-flex-linear-4-xiao-esp32-s3) · [Seeed Studio reSpeaker Lite + XIAO ESP32-S3](https://esphub.ai/boards/seeed-studio/respeaker-lite-xiao-esp32-s3) · [Seeed Studio reSpeaker XVF3800 44 mm + XIAO ESP32-S3 Plus](https://esphub.ai/boards/seeed-studio/respeaker-xvf3800-44-mm-xiao-esp32-s3-plus) · [Seeed Studio reSpeaker XVF3800 + XIAO ESP32-S3](https://esphub.ai/boards/seeed-studio/respeaker-xvf3800-xiao-esp32-s3)
- **Project pages:** [reSpeaker Lite OpenAI Realtime](https://esphub.ai/projects/respeaker-lite-openai-realtime) · [XiaoZhi Voice Assistant for reSpeaker XVF3800](https://esphub.ai/projects/xiaozhi-voice-assistant-for-respeaker-xvf3800)
- **Browse:** [All Seeed Studio boards](https://esphub.ai/boards/seeed-studio) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | PSRAM |
|---|---|---|---|---|
| `seeed-studio/respeaker-flex-circular-4-xiao-esp32-s3` | Seeed Studio reSpeaker Flex Circular-4 + XIAO ESP32-S3 | `esp32s3` | 8 MB (Quad) | Octal |
| `seeed-studio/respeaker-flex-linear-4-xiao-esp32-s3` | Seeed Studio reSpeaker Flex Linear-4 + XIAO ESP32-S3 | `esp32s3` | 8 MB (Quad) | Octal |
| `seeed-studio/respeaker-lite-xiao-esp32-s3` | Seeed Studio reSpeaker Lite + XIAO ESP32-S3 | `esp32s3` | 8 MB (Quad) | Octal |
| `seeed-studio/respeaker-xvf3800-44-mm-xiao-esp32-s3-plus` | Seeed Studio reSpeaker XVF3800 44 mm + XIAO ESP32-S3 Plus | `esp32s3` | 16 MB (Quad) | Octal |
| `seeed-studio/respeaker-xvf3800-xiao-esp32-s3` | Seeed Studio reSpeaker XVF3800 + XIAO ESP32-S3 | `esp32s3` | 8 MB (Quad) | Octal |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `openai-realtime` | [reSpeaker Lite OpenAI Realtime](projects/openai-realtime) | `seeed-studio/respeaker-lite-xiao-esp32-s3` | `f86fa62c-b8de-49e5-9cb4-c3a25bc7acdc` |
| `xvf3800-xiaozhi` | XiaoZhi Voice Assistant for reSpeaker XVF3800 | `seeed-studio/respeaker-xvf3800-xiao-esp32-s3` | `ba3318a8-ee49-4805-956a-875124116361` |

The XVF3800 XiaoZhi project requires the mic array’s [Seeed I²S firmware](https://wiki.seeedstudio.com/respeaker_xvf3800_xiao_getting_started/). Long-press BOOT to open the XiaoZhi provisioning hotspot and short-press BOOT to toggle a conversation. The project includes a [headless simulation](projects/xvf3800-xiaozhi/simulation/README.md).

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
