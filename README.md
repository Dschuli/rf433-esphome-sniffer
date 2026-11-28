# RF433 ESPHome Sniffer

- ESPHome firmware for an ESP32 + CC1101 433 MHz RF sniffer that captures RF remote button presses and forwards them to Home Assistant as events
- Optional Home Assistant dimmer-control script for turning repeated RF button presses into useful brightness changes

This repository contains only the hardware/control pieces from its predecessor project, [rf433-remote-ha-mapper](https://github.com/Dschuli/rf433-remote-ha-mapper). The mapper, learning card, and Home Assistant integration files have moved to the separate [ha-event2action](https://github.com/Dschuli/ha-event2action) project.

## Contents

- [QUICKSTART.md](QUICKSTART.md) - minimal setup flow
- [WIRING.md](WIRING.md) - ESP32, CC1101, and status LED wiring
- [dimmer_control/dimmer_control.yaml](dimmer_control/dimmer_control.yaml) - Home Assistant script
- [esphome/433mhz-sniffer.yaml](esphome/433mhz-sniffer.yaml) - main ESPHome configuration
- [esphome/hardware-config.yaml](esphome/hardware-config.yaml) - pins and RF settings
- [esphome/rf_handlers.h](esphome/rf_handlers.h) - RF debounce and logging handler
- [dimmer_control/README_dimmer_control.md](dimmer_control/README_dimmer_control.md) - optional dimmer script behavior and examples
- [Sniffer Output](#sniffer-output) - using the `esphome.rf433` event in Home Assistant
- [3D printable enclosure](https://www.printables.com/model/1559971-parametric-esp32-esp8266-enclosure-fusion-360) - optional ESP32/CC1101 case

## What This Provides

The ESPHome node listens for 433 MHz RF remote codes and forwards debounced RC Switch events into Home Assistant as `esphome.rf433` events. It also exposes a diagnostic uptime sensor that reports the device uptime in seconds every 60 seconds. The dimmer script can then be called by your own automations or by the separate mapper project to step a light through brightness values.

## Sniffer Output

The final output of the sniffer is a Home Assistant event named `esphome.rf433`. Each debounced RF button press is forwarded with `protocol`, `code`, `command`, and `device_ieee` fields, so Home Assistant can use ordinary event-based automations to react to RF remotes. `command` is currently emitted as an empty string, while `device_ieee` contains the sniffer's MAC address.

The recommended next step is to feed this event into [ha-event2action](https://github.com/Dschuli/ha-event2action). That project provides the mapping and learning-card workflow for turning incoming `esphome.rf433` events into Home Assistant actions, including calls to the optional dimmer-control script in this repository.

## Requirements

### Hardware

- ESP32 development board
- CC1101 433 MHz sub-GHz transceiver module
- WS2812/WS2811 status LED, optional but useful
- Jumper wires, breakout board, or custom wiring
- Optional 3D printed enclosure

### Software

- ESPHome with CC1101 support
- Home Assistant, if you want to receive `esphome.rf433` events or use the dimmer script

## ESPHome Setup

1. Copy the files from [esphome](esphome) into your ESPHome configuration folder:
   - `433mhz-sniffer.yaml`
   - `hardware-config.yaml`
   - `rf_handlers.h`
2. Create `secrets.yaml` in that ESPHome folder:

   ```yaml
   wifi_ssid: "YourWiFiSSID"
   wifi_password: "YourWiFiPassword"
   api_encryption_key: "generate-with-openssl-rand-base64-32"
   ota_password: "generate-with-openssl-rand-hex-16"
   ```

3. Adjust [hardware-config.yaml](esphome/hardware-config.yaml) for your board, LED, CC1101 pins, RF debounce, and logging settings.
4. Flash the device:

   ```bash
   esphome run 433mhz-sniffer.yaml
   ```

## Home Assistant Usage

After the ESPHome device is adopted by Home Assistant, pressing an RF remote button should fire an event named `esphome.rf433` with `protocol`, `code`, `command`, and `device_ieee` fields. Home Assistant should also expose a diagnostic entity named `<friendly name> Uptime`, measured in seconds and updated every 60 seconds.

To verify reception:

1. Open Home Assistant Developer Tools.
2. Go to Events.
3. Listen for `esphome.rf433`.
4. Press a 433 MHz remote button.

For dimming behavior, add [dimmer_control/dimmer_control.yaml](dimmer_control/dimmer_control.yaml) to your Home Assistant scripts and call it from an automation or mapper action. See [dimmer_control/README_dimmer_control.md](dimmer_control/README_dimmer_control.md) for examples.

## Receiver and Home Assistant Controls

The working receiver baseline retains protocols 1 and 8 and reintroduces protocols 2, 4 and 5. Protocol 2 accepts raw pulse-pair counts 28-30 or 32-34; protocols 1, 4 and 5 accept 24-26, and protocol 8 accepts 64-70. Protocol 1 codes below 1024 are rejected. Debounce remains protocol-only to suppress alternating frames from one physical press.

Saved configuration controls are available on the device in Home Assistant:

| Control | Default | Applied |
| --- | --- | --- |
| CC1101 Frequency | 433.92 MHz | Immediately |
| CC1101 Filter bandwidth | 325 kHz | Immediately |
| CC1101 RF symbol rate | 5000 baud | Immediately |
| CC1101 SPI clock | 1000 Hz | After restart |
| RF Tolerance | 55% | Immediately |
| RF Debounce | 350 ms | Immediately |
| RF Idle | 8 ms | After restart |
| RF Pulse filter | 120 us | After restart |
| RF Receive buffer | 20 kB (20,000 bytes) | After restart |
| RF Noise filter symbols | 0 (disabled) | After restart |
| RF Diagnostic dump mode | off | Immediately |
| RF Raw summary logging | off | Immediately |

Change receiver and radio settings with care, and only when necessary to address a specific reception problem. Keep the defaults when reception works reliably. Change one setting at a time and test your remotes before making another change; unsuitable values can cause missed or incorrectly decoded events.

**SPI clock and RF symbol rate are separate settings.** The CC1101 `data_rate` field controls SPI communication; `symbol_rate` controls the radio. The defaults above preserve the configuration confirmed working after correcting the earlier experimental rename. `cc1101_data_rate` remains the SPI clock default; `cc1101_symbol_rate` supplies the separate RF default.

For controls marked **restart required**, edit their values and press **01 Apply receiver settings and restart**. The button flushes saved preferences and reboots the ESP32. Pending values also apply on any other restart. Number controls show saved values; restart-dependent values may not yet match the active receiver. The buffer is allocated only at boot.

To restore every exposed setting, press **02 Reset configuration to HW defaults and restart**. This restores all eleven number controls (including LED brightness), the diagnostic dump selector, and raw summary logging from `hardware-config.yaml`, saves the defaults over existing preferences, then restarts so SPI and receiver startup settings take effect. Wi-Fi/API/OTA credentials and hardware pin definitions are not factory-reset.

Defaults are compiled into the firmware. After changing `hardware-config.yaml`, compile and flash the new firmware before pressing reset; the device cannot read edits to the file on your computer. Every HA control's first-boot value and reset value uses the same substitution from that file, including the separate 1000 Hz SPI clock and 5000 baud RF symbol rate.

The HA Configuration panel sorts by display name. Firmware labels start with `01` for apply/restart, `02` for reset/restart, `03` for diagnostic dump mode and `04` for raw summary logging, so these appear above the numeric settings. These four renamed controls may appear as new HA entities; old entries may remain unavailable. Numeric RF controls retain their names and saved values. The renamed dump selector initially uses its YAML default; raw summary logging retains its separately saved state. User-defined display names in HA can override the firmware labels.

The RF symbol rate, receive buffer and noise filter controls have new entity names so erroneous preferences from the earlier experiment (1000 baud, 4 KB, 20 symbols) are not restored. Other saved controls retain their values. YAML supplies defaults until a preference is saved; later YAML edits do not override saved HA values. HA may retain unavailable old entities, including CC1101 Data rate; use the new explicitly named controls instead.

Keep frequency defaults in MHz, bandwidth in kHz, idle in ms, filter in us and buffer in kb. Radio bandwidth and symbol rate are quantized by the CC1101 hardware; HA displays requested values. Diagnostic dumping supports off, rc_switch and raw; output is sampled at most once per second before extra decoding/logging. Normal debounced event logs remain enabled. The uptime sensor and event fields are unchanged.

Configuration and firmware compilation are checked with ESPHome 2026.11.1 using dummy credentials; physical reception must be verified after flashing with real secrets.

## Configuration Notes

Edit [esphome/hardware-config.yaml](esphome/hardware-config.yaml) to change:

- ESP32 board type
- SPI pins for the CC1101
- RF receive pin
- status LED pin, chipset, RGB order, and brightness
- RF idle/filter/tolerance/buffer settings
- debounce timing
- initial RF logging defaults
- fallback access point credentials

The default debounce of **350 ms** is a reasonable compromise when a remote should simulate a longer press through repeated events, such as hold-to-dim behavior. This requires a remote that transmits repeatedly while held; debounce does not detect a long press itself. If repeated events are not needed, increase the interval to reduce duplicate events from a single press. A longer interval also suppresses rapid separate presses using the same protocol, so test the result with your remotes. Adjust **RF Debounce** in Home Assistant; `rf_debounce_ms` in `hardware-config.yaml` supplies its initial and reset default.

## Project Structure

```text
rf433-esphome-sniffer/
├── dimmer_control/
│   ├── README_dimmer_control.md
│   ├── dimmer_control.yaml
│   └── smart plug-in dimmer case.jpeg
├── esphome/
│   ├── 433mhz-sniffer.yaml
│   ├── hardware-config.yaml
│   └── rf_handlers.h
├── CHANGELOG.md
├── LICENSE
├── QUICKSTART.md
├── README.md
└── WIRING.md
```

## Troubleshooting

**No RF events received**

- Check the CC1101 wiring, especially VCC at 3.3 V and GDO0 to the configured receive pin.
- Check ESPHome logs with `esphome logs 433mhz-sniffer.yaml`.
- Confirm the ESPHome device is online in Home Assistant.
- Try moving the antenna or receiver away from power supplies and Wi-Fi equipment.
- Temporarily enable more RF logging in `hardware-config.yaml`.

**Duplicate or sluggish button behavior**

- Tune **RF Debounce** in Home Assistant (`rf_debounce_ms` supplies its initial and reset default).
- Use lower values for quicker repeated presses.
- Use higher values if a single press creates duplicates.

**Status LED does not behave as expected**

- Confirm `status_led_pin`, `led_chipset`, and `led_rgb_order` in `hardware-config.yaml`.
- Check whether your LED expects 5 V power and a shared ground with the ESP32.

## Acknowledgments

- ESPHome community for the excellent ESP32 platform
- Home Assistant community for inspiration and support
- All contributors and users of this project
- AI-assisted tools were used to support the coding, documentation, and review process. All resulting changes were reviewed and tested by the project maintainer.

## License

This project is open source and available under the MIT License.
