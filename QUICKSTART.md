# Quick Start

This guide gets the remaining ESPHome sniffer and dimmer-control pieces running.

## 1. Wire the Hardware

Minimal CC1101 receiver setup:

```text
CC1101 VCC  -> ESP32 3.3V
CC1101 GND  -> ESP32 GND
CC1101 GDO0 -> ESP32 GPIO13
CC1101 CSN  -> ESP32 GPIO5
CC1101 SCK  -> ESP32 GPIO18
CC1101 MOSI -> ESP32 GPIO23
CC1101 MISO -> ESP32 GPIO19
```

Optional status LED:

```text
LED DATA -> ESP32 GPIO4
LED VCC  -> 5V
LED GND  -> GND
```

See [WIRING.md](WIRING.md) for the full wiring guide.

## 2. Flash the ESP32

Copy these files into your ESPHome configuration folder:

- `esphome/433mhz-sniffer.yaml`
- `esphome/hardware-config.yaml`
- `esphome/rf_handlers.h`

Create `secrets.yaml` next to them:

```yaml
wifi_ssid: "YourWiFiSSID"
wifi_password: "YourWiFiPassword"
api_encryption_key: "generate-with-openssl-rand-base64-32"
ota_password: "generate-with-openssl-rand-hex-16"
```

Flash with ESPHome:

```bash
esphome run 433mhz-sniffer.yaml
```

## 3. Verify RF Reception

Check ESPHome logs:

```bash
esphome logs 433mhz-sniffer.yaml
```

Press a 433 MHz remote button. You should see an RC Switch message with a protocol and code.

In Home Assistant, listen for the event:

- Developer Tools -> Events
- Event type: `esphome.rf433`
- Press the RF button again

The event data should include `protocol` and `code`.

## 4. Optional: Add the Dimmer Script

Copy [dimmer_control/dimmer_control.yaml](dimmer_control/dimmer_control.yaml) into your Home Assistant scripts configuration.

If you use `bounce_at_top`, create a per-light toggle helper named after the light entity with `_dimmer_dir` appended. Example for `light.bedroom_lamp`:

```yaml
input_boolean:
  bedroom_lamp_dimmer_dir:
    name: Bedroom Lamp Dimmer Direction
    icon: mdi:arrow-up-down
```

Call the script from your automation or mapper action:

```json
{"light_entity": "light.bedroom_lamp"}
```

More examples are in [dimmer_control/README_dimmer_control.md](dimmer_control/README_dimmer_control.md).

## Tuning

- Start with **RF Debounce = 350 ms** in Home Assistant (`rf_debounce_ms: 350` in `hardware-config.yaml` supplies the initial and reset default). This is a reasonable compromise for simulating a longer press through repeated events, such as hold-to-dim, when the remote repeats while held.
- If repeated events are not needed, increase debounce to reduce duplicates. Longer intervals also suppress rapid separate presses using the same protocol.
- Change receiver and radio settings with care and only when necessary. Keep working defaults, change one value at a time, and test reception with your remotes.
- Leave diagnostic dump mode and raw summary logging off for everyday use.

See [CONFIGURATION.md](CONFIGURATION.md) for the purpose, defaults and restart requirements of every setting.
