#include <stdbool.h>
#include <stdint.h>
#include "_pin_defs.h"
#include "keycodes.h"
#include "pico/types.h"
#include "pointing_device.h"
#include QMK_KEYBOARD_H

#include "rgblight.h"

#define RELAY_PIN 11
#define RELAY_ON 0
#define RELAY_OFF 1
#define SCROLL_DIVISOR_H 1.0
#define SCROLL_DIVISOR_V 1.0

enum custom_keycodes {
    BALL_SCROLL = QK_KB_0,
};

bool set_scrolling = false;
bool last_led_state;
// Variables to store accumulated scroll values
float scroll_accumulated_h = 0;
float scroll_accumulated_v = 0;
uint16_t mouse_cpi = 800;
uint16_t scroll_cpi = 2000;


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_GRAVE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_CAPS, \
                 KC_ESC, KC_Z, KC_Y, KC_U, KC_O, KC_SEMICOLON, KC_Q, KC_L, KC_D, KC_P, KC_X, KC_PGUP, \
                 KC_QUOTE, MT(MOD_LGUI, KC_C), MT(MOD_LALT, KC_I), MT(MOD_LSFT, KC_E), MT(MOD_LCTL, KC_A), KC_COMMA, KC_K, MT(MOD_RCTL, KC_H), MT(MOD_RSFT, KC_T), MT(MOD_RALT, KC_N), MT(MOD_RGUI, KC_S), KC_V, \
                 CW_TOGG, KC_W, KC_MINUS, KC_EQUAL, KC_DOT, KC_SLASH, KC_J, KC_M, KC_G, KC_B, KC_F, KC_PGDN, \
                 KC_LEFT_BRACKET, KC_LEFT_CURLY_BRACE, KC_LEFT_PAREN, KC_BACKSLASH, \
                 LT(2,KC_SPACE), LT(1,KC_TAB), KC_SPACE, KC_SPACE, LT(2,KC_ENTER), LT(1,KC_R), \
                 KC_BSPC, KC_DEL),
};

/* led_config_t led_config = { {
    // Key Matrix to LED Index
    // Left
    {31859, 26, 47, 559, 55, 44},
    {52, 10246, 45, 46, 8452, 56},
    {41, 29, 9228, 8712, 18, 54},
    {53, 30, 28, 24, 33, 51},
    {NO_LED, NO_LED , 31, 32, NO_LED, 34},
    {NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED},
    {43, NO_LED, 42, NO_LED, 44, NO_LED},

    // Right
    {21, 16, 550, 49, 9, 78},
    {13, 12555, 10, 5, 14358, 25},
    {14, 15, 12823, 13329, 27, 75},
    {20, 36, 7, 19, 39, 57},
    {35, NO_LED, 37, 38, NO_LED, NO_LED},
    {NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED},
    {40, 76, 44, NO_LED, NO_LED, NO_LED}
} };
 */
void keyboard_post_init_user(void) {
    debug_enable=true;
    debug_matrix=true;

  last_led_state = rgblight_get_val() > 0 ? RELAY_ON : RELAY_OFF;
  gpio_set_pin_output(RELAY_PIN);
  gpio_write_pin(RELAY_PIN, last_led_state);
}

void housekeeping_task_user(void) {
  bool leds_on = rgblight_get_val() > 0 ? RELAY_ON : RELAY_OFF;
  if (leds_on != last_led_state) {
    last_led_state = leds_on;
    gpio_write_pin(RELAY_PIN, leds_on);
  }
}

void pointing_device_init_user(void) {
    set_auto_mouse_layer(10); // only required if AUTO_MOUSE_DEFAULT_LAYER is not set to index of <mouse_layer>
    set_auto_mouse_enable(true);         // always required before the auto mouse feature will work
}

//make  BALL_SCROLL a mouse key
bool is_mouse_record_kb(uint16_t keycode, keyrecord_t* record) {
    switch(keycode) {
        case BALL_SCROLL:
            return true;
        default:
            return false;
    }
    return  is_mouse_record_user(keycode, record);
}

// Function to handle mouse reports and perform drag scrolling
report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    // Check if drag scrolling is active
    if (set_scrolling) {
        // Calculate and accumulate scroll values based on mouse movement and divisors
        scroll_accumulated_h += (float)mouse_report.x / SCROLL_DIVISOR_H;
        scroll_accumulated_v += (float)mouse_report.y / SCROLL_DIVISOR_V;

        // Assign integer parts of accumulated scroll values to the mouse report
        mouse_report.h = (int16_t)scroll_accumulated_h;
        mouse_report.v = (int16_t)scroll_accumulated_v;

        // Update accumulated scroll values by subtracting the integer parts
        scroll_accumulated_h -= (int16_t)scroll_accumulated_h;
        scroll_accumulated_v -= (int16_t)scroll_accumulated_v;

        // Clear the X and Y values of the mouse report
        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    return mouse_report;
}

// Function to handle key events and enable/disable drag scrolling
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == BALL_SCROLL && record->event.pressed) {
        mouse_cpi = pointing_device_get_cpi();
        pointing_device_set_cpi(scroll_cpi);
    }
    else {
        pointing_device_set_cpi(mouse_cpi);
    }
    switch (keycode) {
        case BALL_SCROLL:
            // Toggle set_scrolling when DRAG_SCROLL key is pressed or released
            set_scrolling = record->event.pressed;
            break;
        default:
            break;
    }
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
  state = update_tri_layer_state(state, 1, 2, 3);
  state = update_tri_layer_state(state, 6, 7, 8);
  // Function to handle layer changes and disable drag scrolling when not in AUTO_MOUSE_DEFAULT_LAYER
  // Disable set_scrolling if the current layer is not the AUTO_MOUSE_DEFAULT_LAYER
  if (get_highest_layer(state) != AUTO_MOUSE_DEFAULT_LAYER) {
      set_scrolling = false;
  }
  return state;
}
