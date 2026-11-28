# RF433 handheld compatibility

Compatibility checklist for handheld remotes and wireless wall transmitters used with the [RF433 ESPHome sniffer](https://github.com/Dschuli/rf433-esphome-sniffer). Focus: remotes supplied with wireless sockets and lighting switches, particularly in Europe.

The maintainer fills in tested results. No device below is marked tested based on documentation alone. Split family rows into exact model and hardware revision rows as devices become available.

## Status definitions

- **Tested:** confirmed by the maintainer on physical hardware; record the exact model, capture and result.
- **Probably works:** documented encoding fits the current sniffer, subject to a physical test.
- **To be assessed:** exact encoding, frame length or compatibility with the filters still needs investigation.

The assessment column is provisional; the tested column is reserved for the maintainer. A failed test should be recorded explicitly, with the observed behavior.

## Device checklist

| Brand | Handheld or family to identify | Initial assessment | Documented encoding or reason | Tested result (maintainer) |
| --- | --- | --- | --- | --- |
| Sonoff | RM433 | Probably works | Tasmota documents RC Switch protocol 1, 24 decoded bits, base pulse 238 us. Raw pulse-pair count still needs confirmation on this sniffer. | |
| Sonoff | RM433R2 | To be assessed | Verify encoding and length separately from RM433; the product page does not specify them. | |
| Brennenstuhl | RCS 1000 N Comfort bundled remote | Tested ok | DIP-switch socket family; identify remote model and capture timing/length. | |
| Brennenstuhl | Comfort-Line bundled remotes, including RCT/RC CE1 CR 3726 | To be assessed | Self-learning family; record exact remote designation and revision. | |
| Brennenstuhl | Comfort-Line Mini bundled remotes | To be assessed | Record exact model; do not assume the larger Comfort-Line remote uses identical encoding. | |
| Brennenstuhl | Primera-Line RC 2044 bundled remote | To be assessed | Capture individual on/off buttons and master/group buttons. | |
| Intertechno | ITS-150 / older code-wheel handhelds | Tested ok | Identify exact model and compare decoded protocol and raw count with the existing filters. | |
| Intertechno | ITT-1500 / ITLS-16 self-learning handhelds | To be assessed | Assess each model separately; brand alone does not establish encoding. | |
| Intertechno | Wireless wall transmitters (model to record) | To be assessed | Capture each rocker direction and any group functions. | |
| Trust Smart Home / KlikAanKlikUit | AYCT-102 and other handheld models | To be assessed | Establish exact generation, timing and frame length. | |
| Trust Smart Home / KlikAanKlikUit | Wireless wall transmitters (model to record) | To be assessed | Establish exact model and encoding independently of the handhelds. | Trust Smart Home tested ok |
| Smartwares / HomeEasy | Socket-kit remotes and wall transmitters | To be assessed | Separate SH4, SH5 and HE model families when identified. | |
| Chacon / DiO | DiO 1.0 three-channel and sixteen-channel remotes | To be assessed | Assess the 433 MHz generation and exact model; distinguish newer product ranges. | |
| REV Ritter | Socket-kit remotes (model to record) | To be assessed | Record kit and remote identifiers; capture all channels. | |
| ELRO | Socket-kit remotes (model to record) | To be assessed | Identify exact model and generation before assigning compatibility. | |
| Generic / rebranded | EV1527-compatible key fobs | To be assessed | Nominally 24-bit encoding; actual pulse timing and decoder profile must be checked. | |
| Generic / rebranded | PT2262-compatible socket remotes | To be assessed | Check timing, transmitted address/data format and decoded length for each model. | |

## Current sniffer acceptance rules

Baseline reviewed on 2026-11-27. These noise filters include all explicit protocol/bit-length combinations in the [rc-switch known-device list](https://github.com/sui77/rc-switch/wiki/List_KnownDevices), plus the maintainer's existing protocol 8 support:

- Radio: 433.92 MHz, ASK/OOK.
- RC Switch protocols 1, 4 and 5: 24-bit devices, estimated raw count 24–26.
- RC Switch protocol 2: 28- or 32-bit devices, estimated raw count 28–30 or 32–34.
- Protocol 1 codes below 1024 are accepted. The former cutoff remains commented out; it is unverified that the observed low values represent group codes.
- RC Switch protocol 8: estimated raw count 64–70.
- Other RC Switch protocols are discarded by the handler.
- Estimated raw count is `pulses.size() / 2`; it is not necessarily the decoded payload length.
- Same-protocol events within 350 ms are suppressed, including different button codes.

RC Switch protocol numbers identify timing profiles, not brands. Reception, successful decoding and forwarding a Home Assistant event are separate steps; a remote is tested compatible only when the expected event reaches Home Assistant reliably.

## Test record

Copy this record for each physical remote and update its checklist row:

```text
Brand / exact remote model:
Socket kit model / hardware revision:
Sniffer firmware commit / ESPHome version:
Test date:
RC Switch protocol:
Decoded payload bits (if available):
Observed raw pulse-pair count range:
Codes for each button:
Single presses / rapid different-button presses:
Held buttons / repeats / group buttons:
Home Assistant esphome.rf433 events received reliably:
Result: works / partly works / does not work
Required settings or filter changes:
```

## Evidence

- [Tasmota RF communication documentation](https://tasmota.github.io/docs/RF-Protocol/): RM433 example reports `Bits: 24`, `Protocol: 1`, `Pulse: 238`. This is evidence of the encoding, not a physical test with this sniffer.
- [Sonoff RM433R2 product page](https://sonoff.tech/en-uk/products/sonoff-rm433r2-remote-controller): identifies the product as a 433 MHz remote without an explicit frame length.
- [Brennenstuhl wireless socket families](https://www.brennenstuhl.com/de-DE/produkte/funksteckdosen): distinguishes the DIP-switch RCS 1000 N family from self-learning socket families.
- [Sniffer RF handler](https://github.com/Dschuli/rf433-esphome-sniffer/blob/main/esphome/rf_handlers.h): protocol, raw-count, code-value and debounce filters.
- [Sniffer hardware settings](https://github.com/Dschuli/rf433-esphome-sniffer/blob/main/esphome/hardware-config.yaml): frequency, receiver settings and debounce interval.
- [ESPHome RC Switch definitions](https://github.com/esphome/esphome/blob/dev/esphome/components/remote_base/rc_switch_protocol.h): timing profiles used by the decoder.
