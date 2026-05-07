/* Copyright 2023 ~ 2025 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include "keychron_common.h"

enum layers {
    BASE,
    FUNC,
    LAYER2,
    LAYER3,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_numpad_6x5(
        KC_MUTE,  MO(FUNC), KC_ESC,   KC_BSPC,  KC_TAB,
        _______,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
        _______,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS,
        _______,  KC_P4,    KC_P5,    KC_P6,
        _______,  KC_P1,    KC_P2,    KC_P3,    KC_PENT,
        _______,  KC_P0,              KC_PDOT),

    // Hold FUNC (top-left key) to access this layer.
    // PENT toggles LAYER2 on; all other function keys unchanged.
    [FUNC] = LAYOUT_numpad_6x5(
        UG_TOGG,  _______,  KC_MUTE,  KC_VOLD,  KC_VOLU,
        _______,  UG_NEXT,  UG_VALU,  UG_HUEU,  KC_DEL,
        _______,  UG_PREV,  UG_VALD,  UG_HUED,  _______,
        _______,  UG_SATU,  UG_SPDU,  KC_MPRV,
        _______,  UG_SATD,  UG_SPDD,  KC_MPLY,  TG(LAYER2),
        _______,  UG_TOGG,            KC_MNXT),

    // Toggled on from FUNC+PENT. Press PENT to advance to LAYER3.
    // Press ESC to toggle LAYER2 off and return to BASE.
    [LAYER2] = LAYOUT_numpad_6x5(
        _______,  _______,  TG(LAYER2), _______, _______,
        _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  TG(LAYER3),
        _______,  _______,            _______),

    // Toggled on from LAYER2+PENT. Press PENT to toggle LAYER3 off.
    [LAYER3] = LAYOUT_numpad_6x5(
        _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  TG(LAYER3),
        _______,  _______,            _______),
};
// clang-format on

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE]   = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [FUNC]   = {ENCODER_CCW_CW(RM_VALD, RM_VALU)},
    [LAYER2] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [LAYER3] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
};
#endif // ENCODER_MAP_ENABLE

#ifdef RGB_MATRIX_ENABLE

// Solid RGB colors for each layer (R, G, B).
static const uint8_t layer_colors[][3] = {
    [BASE]   = {0,   128, 128}, // teal
    [FUNC]   = {255, 255, 0},   // yellow
    [LAYER2] = {255, 165, 0},   // orange
    [LAYER3] = {255, 0,   0},   // red
};

// Returning false suppresses Keychron's mixed per-key renderer so our
// advanced hook has the final word on every LED.
bool rgb_matrix_indicators_user(void) {
    return false;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer >= sizeof(layer_colors) / sizeof(layer_colors[0])) {
        layer = BASE;
    }

    uint8_t r = layer_colors[layer][0];
    uint8_t g = layer_colors[layer][1];
    uint8_t b = layer_colors[layer][2];

    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, r, g, b);
    }

    return true;
}

#endif // RGB_MATRIX_ENABLE
