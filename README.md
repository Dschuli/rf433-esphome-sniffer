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

The protocol/length filter accepts every combination explicitly documented in the [rc-switch known-device list](https://github.com/sui77/rc-switch/wiki/List_KnownDevices): protocol 1 with 24 bits, protocol 2 with 28 or 32 bits, and protocols 4 and 5 with 24 bits. It retains protocol 8 support (64–70 raw pulse pairs). Length checks use raw pulse-pair estimates, allowing 0–2 extra framing pairs for the listed devices. Protocol 1 codes below 1024 are accepted; the former cutoff remains commented out because the suspected group-code interpretation is unverified. Acceptance by this filter still requires successful RF reception and ESPHome decoding.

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

## Configuration Notes

Edit [esphome/hardware-config.yaml](esphome/hardware-config.yaml) to change:

- ESP32 board type
- SPI pins for the CC1101
- RF receive pin
- status LED pin, chipset, RGB order, and brightness
- RF idle/filter/tolerance/buffer settings
- debounce timing
- raw RF logging
- fallback access point credentials

The default debounce is `350ms`, which is usually a good starting point for RF remotes used as dimmer buttons.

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

- Tune `rf_debounce_ms` in `hardware-config.yaml`.
- Use lower values for quicker repeated presses.
- Use higher values if a single press creates duplicates.

**API connects, then becomes unresponsive or times out disconnecting**

- The disconnect timeout means the device did not answer the API request; it does not identify the underlying cause.
- The receiver defaults to a 4 KB pending buffer and rejects frames with 20 or fewer RMT symbols before decoding. This limits noise processing and the backlog processed in one main-loop pass. Keep these settings when updating an older hardware configuration; a large buffer can worsen latency under continuous RF traffic.
- Logging defaults to `INFO`; keep raw logging and receiver dumping disabled during normal operation. For debugging shorter protocols outside the supported filter, lower `rf_filter_symbols` (use `0` to disable this noise filter).
- If it still stalls, capture USB serial logs through the failure and compare with the CC1101 GDO0 signal disconnected from the ESP32 receive pin to help isolate RF load. Include any buffer-overflow, long-component-operation, or reset messages.
- The startup suggestions for `flash_chip`, `minimum_chip_revision`, and `sram1_as_iram` describe firmware memory optimizations. They do not by themselves indicate a runtime failure. For the reported ESP32 rev3.1, `minimum_chip_revision: "3.1"` can be set under `esp32.framework.advanced`, but only if every board using that configuration is rev3.1 or newer.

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
