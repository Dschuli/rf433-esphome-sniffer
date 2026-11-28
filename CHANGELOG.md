# Changelog

All notable changes to this project will be documented in this file.

## [Unreleased]

Changes since version 1.0.0 (2026-08-31).

### Added

- A linked configuration guide explaining every hardware setting and HA control, including defaults, restart requirements and tuning tradeoffs.

- A saved, live RF Minimum code control for all supported protocols. Only codes strictly greater than the threshold are forwarded; the initial/reset default is 1024 in `hardware-config.yaml`.

- Support for RC Switch protocol 2 with 28- or 32-bit codes and protocols 4 and 5 with 24-bit codes, allowing up to two additional raw framing pairs.
- Saved Home Assistant controls for CC1101 frequency, filter bandwidth, RF symbol rate and SPI clock; receiver idle time, pulse filter, tolerance, buffer size and minimum symbols; debounce timing; and diagnostic logging.
- An apply-and-restart button for settings that require receiver or SPI initialization.
- A reset-to-HW-defaults-and-restart button that restores all configuration controls, including LED brightness and logging, from the compiled `hardware-config.yaml` defaults.
- RF handheld compatibility documentation with device references and a physical test checklist.

### Changed

- Prefix the two action buttons and logging controls with 01-04 so Home Assistant lists actions first, then dump mode and raw summary logging, followed by the numeric settings.

- RF settings can be adjusted from Home Assistant. Live settings apply immediately; startup-dependent settings apply after restart. Saved preferences override YAML defaults until reset.
- Expose the SPI clock and RF symbol rate as separate settings, with explicit defaults of 1000 Hz and 5000 baud respectively in `hardware-config.yaml`.
- Diagnostic logging can be selected at runtime (off, RC Switch or raw pulses), with a separate raw summary switch. Diagnostic output is sampled at most once per second and defaults to off.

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
