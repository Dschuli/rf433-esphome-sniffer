# RF433 Dimmer Control

## Overview


This project provides a flexible dimming solution for integrating 433MHz RF remotes with dimmable lights in Home Assistant. Since typical RF remotes only send discrete button presses (no long-press detection), the script simulates dimming through repeated presses — ideal for mimicking a hold-to-dim effect.

You can choose between two behaviors, both implemented in a single script: `dimmer_control.yaml`:

### Step-by-Step Dimmer

This mode uses a **step-by-step pattern** to simulate dimming. It increases or decreases brightness by a fixed step (e.g., 10%) on each button press. When the brightness reaches a defined limit, the direction reverses (bounce) or wraps.

- **Script**: `dimmer_control.yaml`  
- **Best for**: Simple, linear dimming with a uniform step size
- **Customizable**: Override  `steps`, `min_val`, and `max_val` values per call if needed. Supports bounce or wrap-around behavior.
- **Default values** are defined in the script.

#### Parameters

| Parameter | Required | Default | Description |
| --- | --- | --- | --- |
| `light_entity` | Yes | none | Light entity to control, for example `light.bedroom_lamp`. |
| `steps` | No | `5` | Step size in percent. Use a single number, for example `10`, or a one-item list, for example `[10]`, to use step-by-step mode. |
| `min_val` | No | `0` | Lowest brightness percentage the script should use. Only used in step-by-step mode. |
| `max_val` | No | `100` | Highest brightness percentage the script should use. Only used in step-by-step mode. |
| `bounce_at_top` | No | `true` | When `true`, the script reverses direction at `min_val` and `max_val`. When `false`, it wraps from top to bottom and always steps upward. Requires a per-light direction helper to bounce correctly. |

#### Examples

Use the default 5% step across the full 0-100% range:

```json
{"light_entity": "light.bedroom_lamp"}
```

Use 10% increments between 20% and 80%, reversing direction at each end:

```json
{"light_entity": "light.bedroom_lamp", "steps": 10, "min_val": 20, "max_val": 80, "bounce_at_top": true}
```

Use 15% increments between 10% and 100%, wrapping from 100% back to 10%:

```json
{"light_entity": "light.bedroom_lamp", "steps": 15, "min_val": 10, "max_val": 100, "bounce_at_top": false}
```

The same call in a Home Assistant automation:

```yaml
action:
  - service: script.turn_on
    target:
      entity_id: script.dimmer_control
    data:
      variables:
        light_entity: light.bedroom_lamp
        steps: 10
        min_val: 20
        max_val: 80
        bounce_at_top: true
```

**How it works:**

1. Reads the current brightness and dimming direction (up or down)  
2. Calculates the next brightness by adding or subtracting the step  
3. Applies the new brightness level to the light  
4. Reverses direction at the defined minimum or maximum (if bounce is enabled)
5. Stores direction state in a per-light helper to ensure consistent step behavior (only needed for `bounce_at_top`). 

This works with any light that supports brightness control and provides a straightforward, responsive dimming experience.

---

### Predefined Step Dimmer

This mode cycles through a predefined list of brightness levels (e.g., 10, 30, 60, 100). It's especially useful for lights that dim non-linearly or when you prefer specific preset levels.

- **Script**: `dimmer_control.yaml`  
- **Best for**: Non-linear dimming behavior or consistent preset brightness levels  
- **Customizable**: Define a steps list. Supports bounce or wrap-around behavior.
- **Default values** are defined in the script. Use empty list `[]` to access the default list.

#### Parameters

| Parameter | Required | Default | Description |
| --- | --- | --- | --- |
| `light_entity` | Yes | none | Light entity to control, for example `light.bedroom_lamp`. |
| `steps` | No | `[5, 25, 50, 75, 100]` when passed as `[]` | Brightness percentages to cycle through. Use a list with two or more numbers, for example `[10, 30, 60, 100]`. Values must be between `0` and `100`. |
| `min_val` | No | ignored | Not used in predefined-step mode. The first value in `steps` acts as the minimum. |
| `max_val` | No | ignored | Not used in predefined-step mode. The last value in `steps` acts as the maximum. |
| `bounce_at_top` | No | `true` | When `true`, the script reverses direction at the first and last predefined values. When `false`, it wraps from the last value back to the first. Requires a per-light direction helper to bounce correctly. |

#### Examples

Use the built-in predefined list `[5, 25, 50, 75, 100]`:

```json
{"light_entity": "light.bedroom_lamp", "steps": []}
```

Cycle through custom preset levels and reverse at the top and bottom:

```json
{"light_entity": "light.bedroom_lamp", "steps": [10, 30, 60, 100], "bounce_at_top": true}
```

Cycle through custom preset levels and wrap from 100% back to 10%:

```json
{"light_entity": "light.bedroom_lamp", "steps": [10, 30, 60, 100], "bounce_at_top": false}
```

The same call in a Home Assistant automation:

```yaml
action:
  - service: script.turn_on
    target:
      entity_id: script.dimmer_control
    data:
      variables:
        light_entity: light.bedroom_lamp
        steps:
          - 10
          - 30
          - 60
          - 100
        bounce_at_top: true
```

**How it works:**

1. Identifies the current brightness and nearest matching step  
2. Moves to the next step in the list, based on direction and options  
3. Applies the new brightness level to the light  
4. Reverses direction at the defined minimum or maximum (if bounce is enabled)
5. Stores direction state in a per-light helper to ensure consistent step behavior (only needed for `bounce_at_top`).   

---

Both approaches let you use basic RF remotes to intuitively dim lights, even those without smooth transitions or linear brightness control.

---

## Setup Instructions

### General Setup

#### Per-Light Helper (Required)

You must create a direction helper for each light you want to control and enable `bounce_at_top` behavior. The naming convention entity-name`_dimmer_dir`is mandatory. If not (or incorrectly) set up, the lamp will always be in  wrap-around mode.

- UI: Create Helper → Toggle
- YAML Example:
	```yaml
	input_boolean:
		bedroom_lamp_dimmer_dir:
			name: "Bedroom Lamp Dimmer Direction"
			icon: mdi:arrow-up-down
	```
	Replace `bedroom_lamp` with your actual light entity name.

#### Debounce timing

- **350 ms** is a reasonable compromise when repeated events should simulate a longer press, such as hold-to-dim behavior. A held button must actually transmit repeated frames; debounce does not provide long-press detection.
- Adjust **RF Debounce** in Home Assistant. Its initial and reset default is `rf_debounce_ms: 350` in `esphome/hardware-config.yaml`.
- Lower values allow faster repeated dimming steps but may let duplicate events through.
- If repeated events are not needed, increase debounce to reduce duplicates. Longer intervals also suppress rapid separate presses using the same protocol and slow repeated dimming steps.
- Change receiver and radio settings with care and only when necessary; keep working defaults and test one change at a time.
- If dimming feels too slow, also check the light's transition settings.

---


### Dimmer Control Script Setup

1. Add `dimmer_control.yaml` to your Home Assistant scripts.
2. Ensure helpers are set up (see above).
3. All defaults are set in the script itself. You can override `steps`, `bounce_at_top`, `min_val`, and `max_val` per call if desired (in the `variables:` section).

---

### Map RF Buttons to script calls/actions (Both Approaches)

The recommended way to map incoming RF button presses is the [Event2Action](https://github.com/Dschuli/ha-event2action) project. It provides a learning card for mapping events to actions and includes custom support for entering the dimmer parameters or choosing predefined parameter sets.

- **Entity**: `script.dimmer_control`
- **Service**: `script.turn_on`
- **Service data**: Pass the same parameters shown in the examples above.

You can also call the script from a regular Home Assistant automation with the same parameters.


## Bonus: DIY Smart Plug-In Dimmer

Since RF433 plug-in dimmers are hard to find, you can repurpose an old RF433 plug/dimmer case by removing the original circuitry and installing a smart wall/inline dimmer module instead. This gives you a compact, plug-in form factor with modern smart home capabilities. For high-power dimmer loads (such as high-wattage halogen lamps), ensure your enclosure has adequate ventilation or cooling cutouts to prevent overheating.

See `smart plug-in dimmer case.jpeg` for a reference implementation.
