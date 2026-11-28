# Changelog

All notable changes to this project will be documented in this file.

## [Unreleased]

### Changed

- Reintroduce protocols 2 (28/32 bits), 4 and 5 (24 bits), allowing up to two raw framing pairs. Keep the confirmed working SPI/radio settings, protocol 1 short-code cutoff and protocol-only debounce.

- Restore the sniffer configuration from `4404cb7`, before the recent protocol/filter changes and HA RF controls: protocol 1 codes below 1024 rejected, 20 KB receive buffer, and no short-symbol filter.
- RF settings are read directly from `hardware-config.yaml`; saved experimental HA RF settings are ignored. Retain the existing uptime sensor and event fields.
- Restore the original CC1101 `data_rate` SPI clock setting (1000 Hz) and leave RF `symbol_rate` unspecified (ESPHome default 5000 baud). Correct the experimental rename: these fields configure different hardware settings.



## [1.0.0] - 2026-08-31

### Added

- Added the ESPHome device uptime sensor with a 60-second update interval.
- Added the device IEEE address, derived from the ESP32 MAC address, to forwarded RF433 events.
- Added an empty `command` field to the forwarded event signature for compatibility with event consumers.
- Added ESPHome-specific ignore rules for generated files and `secrets.yaml`.
  
## [Initial - no release tag] -2026-06-25

### Changed

- Removed the Home Assistant mapper, learning card, editor, helper docs, and related screenshots after moving that functionality to a separate project.
- Refocused this repository on the ESPHome RF433 sniffer and dimmer-control script.
- Updated documentation to describe the smaller project scope.
- Updated the README event examples and documentation for the extended event signature.
- Updated the addressable LED configuration to use ESPHome's `channel_colors` option.

### Kept

- ESPHome ESP32 + CC1101 sniffer configuration.
- RF debounce and event forwarding handler.
- Home Assistant dimmer-control script and dimmer setup notes.

## Project Structure Created - January 2026

Initial project setup included:

- `esphome/` - ESP32 firmware configuration
- `homeassistant/` - Home Assistant mapper and learning UI integration files
- `dimmer_control/` - reusable dimmer-control script
- Documentation files
