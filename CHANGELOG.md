# Changelog

All notable changes to this project will be documented in this file.

## [Unreleased]

### Changed

- Removed the Home Assistant mapper, learning card, editor, helper docs, and related screenshots after moving that functionality to a separate project.
- Refocused this repository on the ESPHome RF433 sniffer and dimmer-control script.
- Updated documentation to describe the smaller project scope.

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
