# Configuration Guide

This guide explains the settings in [hardware-config.yaml](esphome/hardware-config.yaml), the device controls in Home Assistant, and the connection settings in [433mhz-sniffer.yaml](esphome/433mhz-sniffer.yaml). For physical connections, see [WIRING.md](WIRING.md).

## Before changing settings

Keep the defaults if your remotes work reliably. Change receiver and radio settings with care, and only when necessary to address a specific problem. Change one value at a time and test all affected remotes. A setting that improves one remote can make another less reliable.

The defaults below are the project's current settings, not universal values for every receiver or remote. In particular, **SPI clock and RF symbol rate are different settings**.

## Where settings are saved

- **Home Assistant controls** save their values on the ESP32. Settings marked immediate apply without a restart. Settings marked restart required are saved but remain pending until the device restarts.
- **hardware-config.yaml** supplies each control's initial and reset default. Saved HA values take precedence, so editing a YAML default alone does not replace an existing saved value.
- **Board, pin, LED hardware, names and connection settings** require editing YAML and compiling/flashing firmware. They are not adjustable through these HA controls.

Defaults are compiled into the running firmware. After editing `hardware-config.yaml`, compile and flash before using reset-to-defaults. The ESP32 cannot read changes to the file on your computer.

The device page lists the two numbered action buttons first, then the numbered logging controls, followed by the numeric configuration controls. HA display-name overrides can change that alphabetical order.

## Action buttons

| Button | What it does |
| --- | --- |
| **01 Apply receiver settings and restart** | Saves pending preferences and restarts the ESP32. Use after changing any control marked restart required. Any other restart also applies those pending values. |
| **02 Reset configuration to HW defaults and restart** | Restores every number and logging control, including LED brightness, to the defaults compiled from `hardware-config.yaml`, saves them over existing preferences, and restarts. |

Reset-to-defaults is not a factory reset: it does not erase Wi-Fi/API/OTA credentials or change hardware pins. A restart briefly interrupts reception and the HA connection. Restart-dependent controls display the saved value, which may not yet be active.

## CC1101 radio and SPI settings

| HA control | YAML default key | Default | Applies |
| --- | --- | --- | --- |
| CC1101 Frequency | `cc1101_frequency` | 433.92 MHz | Immediately |
| CC1101 Filter bandwidth | `cc1101_filter_bandwidth` | 325 kHz | Immediately |
| CC1101 RF symbol rate | `cc1101_symbol_rate` | 5000 baud | Immediately |
| CC1101 SPI clock (restart required) | `cc1101_data_rate` | 1000 Hz | After restart |

**Frequency** is the radio channel the CC1101 listens to. It must match your remote; a different channel can make signals disappear. The HA control permits values from 300 to 928 MHz, but the chip supports three separate bands: **300-348 MHz, 387-464 MHz and 779-928 MHz**, not continuous coverage between them. Software changes the tuning frequency within those bands; it cannot retune the module's physical RF matching components or antenna. A module built for 433 MHz is not automatically a reliable 868/915 MHz receiver just because its software accepts that frequency. Use a module and antenna designed for the intended band. See the [TI CC1101 specifications](https://www.ti.com/product/CC1101) and [datasheet, RF matching and antenna sections](https://www.ti.com/lit/ds/symlink/cc1101.pdf).

**Filter bandwidth** is how wide a slice of radio frequencies the receiver accepts around the selected frequency. A narrower setting may reduce interference but can miss a remote whose signal falls outside that slice. A wider setting admits more nearby signals and noise. The HA range is 58-812 kHz. The radio rounds requested bandwidths to its supported hardware values; HA shows the requested value.

**RF symbol rate** tunes how the radio interprets the signal's changes over time. It is not the rate of HA events, button repeats, or dimming steps. An unsuitable value can distort reception or produce incorrect codes. The HA range is 600-500,000 baud; the radio approximates the requested rate using its hardware settings. Keep 5000 baud unless there is a specific reason to change it.

**SPI clock** sets the speed of wired communication between the ESP32 and CC1101. It does not set the over-the-air rate. The HA range is 1000-1,000,000 Hz. The project's working default is 1000 Hz; it is intentionally independent of the 5000 baud RF setting. In the CC1101 YAML block, `data_rate` is the SPI field and `symbol_rate` is the radio field. Do not substitute one for the other.

## Receiver and event filtering

| HA control | YAML default key | Default | Applies |
| --- | --- | --- | --- |
| RF Idle (restart required) | `rf_idle` | 8 ms | After restart |
| RF Pulse filter (restart required) | `rf_filter` | 120 us | After restart |
| RF Tolerance | `rf_tolerance` | 55% | Immediately |
| RF Receive buffer (restart required) | `rf_buffer_size` | 20 kB | After restart |
| RF Noise filter symbols (restart required) | `rf_filter_symbols` | 0 | After restart |
| RF Debounce | `rf_debounce_ms` | 350 ms | Immediately |
| RF Minimum code | `rf_minimum_code` | 1024 | Immediately |

### RF Idle: deciding where a frame ends

Idle time is how long the input must remain unchanged before the receiver considers a frame complete. Too short can split a valid frame; too long can combine separate frames and delay processing. The HA range is 1-65 ms, in 0.1 ms steps. A longer idle setting does not add long-press detection.

### RF Pulse filter: suppressing very brief changes

The pulse filter suppresses brief input changes that may be electrical glitches or RF noise. Raising it too far can also remove short pulses belonging to a valid remote signal. Lowering it can admit more noise. The HA range is 0-1000 microseconds (`us`); 1000 us equals 1 ms. Zero disables this pulse-width filtering.

### RF Tolerance: accepting timing variations

Tolerance describes how far received pulse timings may differ from the decoder's expected timings. Increasing it can accommodate more variation but can also accept incorrect matches. Reducing it makes matching stricter and may reject valid presses. The HA range is 1-100 percent. It is not a signal-strength or reception-range setting.

### RF Receive buffer: holding pending frames

The buffer holds received data while the ESP32 processes it. A larger buffer can absorb bursts, but uses more memory and can hold a larger backlog. A smaller buffer can drop frames if it fills. Increasing it does not improve radio sensitivity. The HA range is 2-32 kB, where 1 kB is 1000 bytes; the default 20 kB is 20,000 bytes. Memory is allocated at startup, so changes require restart.

### RF Noise filter symbols: dropping short bursts

This filter discards bursts containing the selected number of RMT hardware symbols or fewer, before normal decoding. An RMT symbol describes pulse timing; it is not the numeric RF code or necessarily one decoded data bit. Zero disables this short-burst filter. Increasing it can reduce noise processing but can also discard legitimate short frames. The HA range is 0-192 symbols.

This setting is separate from RF Pulse filter, which filters pulse duration, and RF Minimum code, which filters the decoded numeric value.

### RF Debounce: suppressing repeated events

Debounce limits how often accepted same-protocol frames produce HA events. The default **350 ms** is a reasonable compromise when a remote should simulate a longer press through repeated events, such as hold-to-dim. This requires a remote that actually repeats while held; debounce does not detect a long press itself. See the [dimmer guide](dimmer_control/README_dimmer_control.md#debounce-timing).

If repeated events are not needed, increase debounce to reduce duplicates from one physical press. Longer intervals also suppress rapid separate presses using the same protocol and slow repeated dimming steps. Lower values allow faster repeats but can let duplicates through. The HA range is 0-5000 ms; zero disables time-based suppression.

Debounce deliberately compares protocol and time, not code equality: some protocol 8 remotes alternate frames for a single press. Different codes or buttons using the same protocol within the interval are also suppressed. Different protocols can still produce events close together.

### RF Minimum code: rejecting low numeric values

Every supported protocol requires **code > threshold**. At the default 1024, codes 1024 and below are rejected; 1025 passes this check but must still pass decoding, frame-length and debounce checks. At zero, code 0 is still rejected.

Raising the threshold can suppress low-valued fragments, but can also exclude legitimate commands. It cannot catch every malformed frame: a fragment may still have a large numeric value. The HA threshold range is 0-16,777,215 so every integer is represented exactly. Received codes are still compared as 64-bit integers; this limit applies only to the configurable threshold.

The threshold applies to forwarded events and the `RCS_DEB` log. Diagnostic dumps can display codes that this filter rejects.

### Protocol and frame-length checks

The firmware accepts protocols 1, 2, 4, 5 and 8. Protocols 1, 4 and 5 require raw pulse-pair counts 24-26; protocol 2 requires 28-30 or 32-34; protocol 8 requires 64-70. These counts include possible framing pulses and are not exact decoded payload lengths. These protocol/length checks are fixed in `rf_handlers.h`, not HA settings. See the [compatibility notes](docs/rf433-handheld-compatibility.md).

## Logging controls

| HA control | YAML default key | Default | Applies |
| --- | --- | --- | --- |
| 03 RF Diagnostic dump mode | `rf_dump_mode` | `off` | Immediately |
| 04 RF Raw summary logging | `enable_raw_logging` | `0` (off) | Immediately |

**Diagnostic dump mode** has three choices: `off` skips diagnostic dumps; `rc_switch` logs decoded RC Switch samples; `raw` logs samples of received pulse timings. Dumps are diagnostic samples, not a record of every press or just the events accepted for HA. They can show frames rejected by the normal event filters.

**Raw summary logging** logs pulse count and an estimated bit count without listing all pulse timings. It is independent of dump mode: a summary can be enabled with dumps off. The YAML default uses `0` for off and `1` for on.

Diagnostic output is sampled at most once per second, before extra dumping work. This sampling does not throttle normal RF events. Leave diagnostics off for everyday use. Accepted events still produce normal `RCS_DEB` messages. These logs are read through ESPHome logs; the logging controls do not create extra HA RF events.

## Status LED settings

| Setting | Default | Meaning |
| --- | --- | --- |
| `led_chipset` | WS2811 | LED hardware type; it must match the connected LED. |
| `led_rgb_order` | GRB | Order in which the LED expects its color channels. Wrong order gives incorrect colors. |
| `led_num_leds` | 1 | Number of LEDs in the strip or chain. |
| `led_brightness` | 20 | Initial/reset brightness as a percentage. The saved HA number control permits 1-100 and applies immediately. |
| `led_brightness_name` | RF433 Status LED brightness | Name of that HA brightness control. |

Pin, chipset, color order, LED count and control-name changes require recompilation and flashing. LED brightness is included in reset-to-defaults. The LED shows green for Wi-Fi connected, red for disconnected, and briefly flashes red when an RF event is sent. These status patterns are fixed in the main YAML.

## Board, wiring and device names

These settings require recompilation and flashing. Match the selected pins to the physical wiring; see [WIRING.md](WIRING.md).

| Setting | Default GPIO Pin | Meaning |
| --- | --- | --- |
| `spi_clk_pin` | 18 | Clock connection from ESP32 to CC1101. |
| `spi_miso_pin` | 19 | Wired data from CC1101 to ESP32. |
| `spi_mosi_pin` | 23 | Wired data from ESP32 to CC1101. |
| `cc1101_cs_pin` | 5 | Chip-select connection used to address the CC1101 over SPI. |
| `rf_receiver_pin` | 13 | ESP32 input wired to the CC1101's GDO0 signal output. This single setting selects the receive connection. |
| `status_led_pin` | 4 | ESP32 output connected to the LED's data input. |

| Setting | Default | Meaning |
| --- | --- | --- |
| `esp32_board` | `esp32dev` | ESPHome board definition for the ESP32 development board. |
| `device_name` | `433mhz-sniffer-esp32` | Node/network name, defined in the main YAML substitutions. |
| `friendly_name` | 433MHz Sniffer ESP32 | Human-readable device name, also defined in the main YAML substitutions. |

Hardware pins are separate from the live tuning controls. Changing HA settings cannot correct a mismatched physical pin assignment.

## Wi-Fi, API and update settings

Create `esphome/secrets.yaml` as shown in the [README setup steps](README.md#esphome-setup). There are no built-in defaults for the four secrets below.

| Setting | Location | Meaning |
| --- | --- | --- |
| `wifi_ssid` | `secrets.yaml` | Name of the Wi-Fi network the ESP32 should join. |
| `wifi_password` | `secrets.yaml` | Password for that Wi-Fi network. |
| `api_encryption_key` | `secrets.yaml` | Encryption key used for the ESPHome connection to HA. |
| `ota_password` | `secrets.yaml` | Password used to authorize over-the-air firmware updates. |
| `fallback_ap_ssid` | `hardware-config.yaml`, default `433MHz-Sniffer Fallback` | Name of the fallback hotspot used if normal Wi-Fi connection fails. |
| `fallback_ap_password` | `hardware-config.yaml`, default `433Sniffer` | Password for that fallback hotspot. |

These connection settings require recompilation and flashing. Resetting the HA configuration controls does not reset these credentials. Replace example/fallback credentials with values appropriate for your installation.

## Units and restoring defaults

Keep YAML defaults in the units used by the supplied configuration: frequency in `MHz`, bandwidth in `kHz`, idle time in `ms`, pulse filtering in `us`, and buffer size in `kb`. SPI clock is a numeric value in Hz, RF symbol rate in baud, debounce in milliseconds, and minimum code a plain integer. The HA controls already label their units.

For a receiver setting change that did not help, restore its previous value or use **02 Reset configuration to HW defaults and restart** to restore all controls. If you changed YAML defaults, reset uses the defaults from the last firmware you flashed, not the current file on your computer.
