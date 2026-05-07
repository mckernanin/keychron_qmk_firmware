# layer-based-backlight keymap for Keychron Q0 Plus

Per-key RGB color changes based on the active layer. All 26 LEDs show a
single solid color determined by `get_highest_layer(layer_state)`.

## Layer → RGB color map

| Layer | Name   | Color  | RGB value      |
|-------|--------|--------|----------------|
| 0     | BASE   | Teal   | (0, 128, 128)  |
| 1     | FUNC   | Yellow | (255, 255, 0)  |
| 2     | LAYER2 | Orange | (255, 165, 0)  |
| 3     | LAYER3 | Red    | (255, 0, 0)    |

## Implementation

`rgb_matrix_indicators_user()` returns `false`, which causes Keychron's
`rgb_matrix_indicators_kb()` to skip `rgb_matrix_indicators_keychron()`.
`rgb_matrix_indicators_advanced_user()` then paints every LED in
`[led_min, led_max)` with the layer color. This runs last in the render
loop, so nothing overwrites it.

## Layer navigation

| Action                        | Result                        |
|-------------------------------|-------------------------------|
| Hold FUNC key (top-left)      | Enter FUNC layer (yellow)     |
| FUNC + PENT                   | Toggle LAYER2 on (orange)     |
| LAYER2 + PENT                 | Toggle LAYER3 on (red)        |
| LAYER3 + PENT                 | Toggle LAYER3 off → LAYER2   |
| LAYER2 + ESC                  | Toggle LAYER2 off → BASE     |
| Encoder scroll                | Volume up/down (all layers)   |
| FUNC + Encoder scroll         | RGB brightness up/down        |
