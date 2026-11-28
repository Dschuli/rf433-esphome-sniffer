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

## Restored Original Receiver

The main sniffer configuration has been restored to the version before the recent protocol and HA-control changes (`4404cb7`). Protocols 2, 4 and 5 have now been reintroduced to that working baseline: protocol 2 accepts raw pulse-pair counts 28-30 or 32-34; protocols 4 and 5 accept 24-26, as protocol 1 does. Protocol 8 retains 64-70. The protocol 1 cutoff below 1024, protocol-only debounce, original 20 KB buffer, and absence of `filter_symbols` are unchanged. RF settings come directly from `hardware-config.yaml`; the experimental HA RF controls are no longer exposed and their saved values are ignored. The existing uptime sensor and event fields remain.

The original CC1101 `data_rate: ${cc1101_data_rate}` field is retained. It configures the SPI clock (1000 Hz), not the radio symbol rate. No `symbol_rate` is specified; ESPHome 2026.8.0 and 2026.11.1 default that radio setting to 5000 baud. The earlier experimental rename to `symbol_rate` changed two independent settings and has been corrected. This restores the project configuration, not the ESPHome/framework version of an older firmware image. Compile and flash the normal `433mhz-sniffer.yaml` configuration to apply the rollback.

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
