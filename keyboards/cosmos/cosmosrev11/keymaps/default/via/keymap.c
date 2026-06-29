#include QMK_KEYBOARD_H

#include "rgblight.h"

#define RELAY_PIN 11
#define RELAY_ON 0
#define RELAY_OFF 1

bool last_led_state;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_GRAVE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_CAPS, KC_ESC, KC_Z, KC_Y, KC_U, KC_O, KC_SEMICOLON, KC_Q, KC_L, KC_D, KC_P, KC_X, KC_PGUP, KC_QUOTE, MT(MOD_LGUI, KC_C), MT(MOD_LALT, KC_I), MT(MOD_LSFT, KC_E), MT(MOD_LCTL, KC_A), KC_COMMA, KC_K, MT(MOD_RCTL, KC_H), MT(MOD_RSFT, KC_T), MT(MOD_RALT, KC_N), MT(MOD_RGUI, KC_S), KC_V, KC_SPACE, KC_W, KC_MINUS, KC_EQUAL, KC_DOT, KC_SLASH, KC_J, KC_M, KC_G, KC_B, KC_F, KC_PGDN, KC_LEFT_BRACKET, KC_LEFT_CURLY_BRACE, KC_LEFT_PAREN, KC_BACKSLASH, KC_TAB, KC_SPACE, KC_SPACE, KC_SPACE, KC_R, KC_ENTER, KC_BSPC, KC_DEL),
};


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
