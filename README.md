# awesome-seeed-studio-respeaker

EspHub projects and firmware examples for the **Seeed Studio reSpeaker** series (`seeed-studio/respeaker-flex-circular-4-xiao-esp32-s3`, `seeed-studio/respeaker-flex-linear-4-xiao-esp32-s3`, `seeed-studio/respeaker-lite-xiao-esp32-s3`, `seeed-studio/respeaker-xvf3800-44-mm-xiao-esp32-s3-plus`, `seeed-studio/respeaker-xvf3800-xiao-esp32-s3`).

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
| `blink` | reSpeaker Flex Blink | `seeed-studio/respeaker-flex-circular-4-xiao-esp32-s3`, `seeed-studio/respeaker-flex-linear-4-xiao-esp32-s3` | `a8ab3190-a6f0-4e56-84d4-8d4b0dc50c34` |
| `rgb-blink` | reSpeaker Lite RGB Blink | `seeed-studio/respeaker-lite-xiao-esp32-s3` | `d1c68e0b-f83c-4daa-a7f4-ea26da625741` |
| `xvf3800-44-mm-ring-color` | reSpeaker XVF3800 44 mm Ring Color | `seeed-studio/respeaker-xvf3800-44-mm-xiao-esp32-s3-plus` | `14e68125-adba-4e79-8fc4-4e8e189b2329` |
| `xvf3800-ring-color` | reSpeaker XVF3800 Ring Color | `seeed-studio/respeaker-xvf3800-xiao-esp32-s3` | `c07a6ecc-d69f-43b0-93e4-e2ff106e052a` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
