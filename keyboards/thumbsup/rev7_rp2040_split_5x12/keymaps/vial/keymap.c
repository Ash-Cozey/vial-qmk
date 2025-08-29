/* Copyright 2022
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H


// Defines names for use in layer keycodes and the keymap
enum layer_names {
    _QWERTY,
    _BLANK,
    _MOUSEARROWS,
    _NUMPAD,
    _FKEYS,
    _ENTHIUM,
    _MOUSEARROWS2,
    _NUMPAD2,
    _FKEYS2,
    _BLANK2
};

// Defines the keycodes used by our macros in process_record_user
enum custom_keycodes {
    QWERTY = SAFE_RANGE,
    NUMPAD,
    // These three wiil work as RAISE, LOWER  and ADJUST in the original PLANCK
    LTENTER = LT(_MOUSEARROWS,KC_SPC),
    LTTAB = LT(_NUMPAD,KC_SPC),
    NUMBERS,
    PLOVER,
    STENO_TXBOLT,
    PLOVER2,
    STENO_TXBOLT2,
    EXT_PLV,
    EXT_PLV2
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {


/* Qwerty
 * ,-----------------------------------------++-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  ||   6  |   7  |   8  |   9  |   0  | Del  |
 * |------+------+------+------+------+------++------+------+------+------+------+------|
 * | Esc  |   Q  |   W  |   E  |   R  |   T  ||   Y  |   U  |   I  |   O  |   P  |BackSp|
 * |------+------+------+------+------+------++------+------+------+------+------+------|
 * | Tab  |   A  |   S  |   D  |   F  |   G  ||   H  |   J  |   K  |   L  |   ;  |Enter |
Hold:
   Extra-Rt
 * |------+------+------+------+------+------||------+------+------+------+------+------|
 * | Ctrl |   Z  |   X  |   C  |   V  |   B  ||   N  |   M  |   ,  |   .  |   /  |RCtrl |
 * +------+------+------+------+------+------++------+------+------+------+------+------+
		 |  GUI | Alt  |      |      ||      |      | RAlt | Menu |
	      |  +------+------+      |      ||      |      +------+------+   |
Hold:  	      |	               | LSft |CursLt||CursRt| RSft |                 |
Single hit:   |		       |      |Space ||Space |      |                 |
              |                +------+------||------+------+                 |
              +------>                | Space||Space |              <---------+
                                      +------||------+

 */
[_QWERTY] = LAYOUT_ortho_5x12( \
 KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_DEL, \
 KC_ESC, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSPC, \
 KC_PGUP, LGUI_T(KC_A), LALT_T(KC_S), LSFT_T(KC_D), LCTL_T(KC_F), KC_G, KC_H, RCTL_T(KC_F), RSFT_T(KC_K), RALT_T(KC_L), RGUI_T(KC_SCLN), KC_ENT, \
 KC_PGDN, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_MINS, \
 CW_TOGG, OSM(MOD_LALT), LT(3, KC_TAB), LT(2, KC_SPC), RSFT_T(KC_BSPC), RSFT_T(KC_DEL), LT(3, KC_SPC), LT(3, KC_ENT), OSM(MOD_RALT), RGUI_T(KC_BSLS) \
),



/*

Layers below are used on top of QWERTY layer defined above.
(Except the PLOVER/STENO layers.)
                                          +-------+
The keys which are shown empty, like this: |       |, represent a transparent key,
                                           +-------+
meaning the key from the underlaying layer (i.e. QWERTY) will be used.
In the keymaps those keys are defined as "KC_TRNS".

                                           +-------+         +-------+
The keys which are shown solid, like this: | XXXXX | or this |  ...  |, represent an opaque/blocking key?
                                           +-------+         +-------+
Such key is not doing anything in that layer nor allowing the key from the underlaying layer
to be invoked.
In the keymaps those keys are defined as "XXXXXXX".

Most of the modifiers are the same in all layers.
So in most layers they are defined as transparent keys,
letting the keys from QWERTY layer to do the work.

With that idea all the layers below leave the unmodified keys as transparent keys.
In the same time - the layers block the keys that have no sense to be used
in that given layer. For instance in the cursor control layers
some of the keys are not used in the layer, but they are blocked to avoid
alpha-keys from QWERTY layer to appear.

For the same reason the keymaps below are shown simplified,
without separate thumbcluster.

*/
[_BLANK] =  LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
),



/* Cursor Control on the right (Right Space)
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |Break |WheelD|MousUp|WheelU| Del  |  Ins | Home |  Up  | End  |   `  | Del  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |SelAll|MousLt|MousDn|MousRt| ...  | PgUp | Left | Down |Right | ...  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy | Paste| ...  | PgDn |MsBtLe|MsBtMi|MsBtRt| ...  |      |
 * `------+------+------+------+------+------+------+------+------+------+------+------.
 *               |      |      |      |      |   X  |      |      |      |
 *               `-------------------------------------------------------'
 */
[_MOUSEARROWS] = LAYOUT_ortho_5x12( \
  KC_TRNS, KC_TRNS,          KC_TRNS,      KC_TRNS,      KC_TRNS,      KC_TRNS,             KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
  KC_TRNS, KC_BRK,           KC_WH_D,      KC_MS_U,      KC_WH_U,      KC_DEL,              KC_PGUP,  KC_HOME, KC_UP,   KC_END,  KC_GRV,  KC_DEL, \
  KC_ENT,  LCTL(KC_A),       KC_MS_L,      KC_MS_D,      KC_MS_R,      XXXXXXX,             KC_PGDN,  KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX, KC_TRNS, \
  KC_TRNS, LCTL(KC_Z),       LSFT(KC_DEL), LCTL(KC_INS), LSFT(KC_INS), XXXXXXX,             KC_INS,   KC_BTN1, KC_BTN3, KC_BTN2, XXXXXXX, KC_TRNS, \
    	    		     KC_TRNS,      KC_TRNS,      KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS           \
),



 /* Cursor Control on the left (Left Space)
 * ,-----------------------------------------------------------------------------------.
 * |      |Break | Home |  Up  | End  |  Ins | Del  |WheelU|MousUp|WheelD|   `  | Del  |
 * |------+------+------+------+------+------+-------------+------+------+------+------|
 * | Enter|SelAll|Right | Down | Left | PgUp | xxx  |MousLt|MousDn|MousRt| xxx  |Enter |
 * |------+------+------+------+------+------+------|------+------+------+------+------|
 * |      | xxx  |MsBtRt|MsBtMi|MsBtLe| PgDn | xxx  | Cut  | Copy | Paste| xxx  |      |
 * `------+------+------+------+------+------+------+------+------+------+------+------.
 *               |      |      |      |   X  |       |      |      |      |
 *               `-------------------------------------------------------'
 */
[_NUMPAD] = LAYOUT_ortho_5x12( \
  KC_TRNS, KC_TRNS,         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS, KC_TRNS,	     KC_TRNS,      KC_TRNS,      KC_TRNS, KC_TRNS, \
  KC_TRNS, KC_BRK,          KC_HOME, KC_UP,   KC_END,  KC_PGUP,       KC_DEL,  KC_WH_U,      KC_MS_U,      KC_WH_D,      KC_GRV,  KC_DEL, \
  KC_ENT,  LCTL(KC_A),      KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN,       XXXXXXX, KC_MS_L,      KC_MS_D,      KC_MS_R,      XXXXXXX, KC_TRNS, \
  KC_TRNS, XXXXXXX,         KC_BTN2, KC_BTN3, KC_BTN1, KC_INS,        XXXXXXX, LCTL(KC_DEL), LCTL(KC_INS), LSFT(KC_INS), XXXXXXX, KC_TRNS, \
    	    		     KC_TRNS,      KC_TRNS,      KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS           \

),


 /* Numbers on the home row, FNs on the top row, symbols in the second row
 * (Lower or Raise)
 * ,-----------------------------------------------------------------------------------.
 * |      |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  |BackSp|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |   F1 |   F2 |   F3 |   F4 |   F5 |   F6 |   F7 |   F8 |   F9 |   F10| Enter|
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |  F11 |  F12 | LAlt |LShift| LAlt | RAlt |RShift|   ,  |   .  |   /  |      |
 * `------+------+------+------+------+------+------+------+------+------+------+------.
 *               |      |      |      |      |      |      |      |      |
 *               `-------------------------------------------------------'
 */
[_FKEYS] = LAYOUT_ortho_5x12( \
  KC_TRNS, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_TRNS, \
  KC_TRNS, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC, \
  LT(_ENTHIUM,KC_TAB), KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9, KC_F10,  KC_TRNS, \
  KC_TRNS, KC_F11,  KC_F12,  KC_LALT, KC_LSFT, KC_LALT, KC_RALT, KC_RSFT, KC_COMM, KC_DOT,  KC_SLSH, KC_TRNS, \
    	    		     KC_TRNS,      KC_TRNS,      KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS           \
),

/* ExtraRightSide (the keys from the right side which did not fit into the matrix)
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |BREAK |PLOVR2|PLOVER|TxBOLT|TxBlt2|   `  |   =  |   (  |   )  |   -  |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |******|      |      |      |      |      |      |      |      |      |  '   |      |
   This is the
   key turning
   this layer on
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |NUMPAD|      |      |      |      |   [  |   ]  |  \   |      |
 * `------+------+------+------+------+------+------+------+------+------+------+------.
 *               |      |      |      |      |      |      |      |      |
 *               `-------------------------------------------------------'
 */
[_ENTHIUM] = LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
),

/* The right side turned into a numpad, set as default layer.
 *
 * ,-----------------------------------------||-----------------------------------------.
 * |  Esc |      |      |      |      |      ||   /  |   7  |   8  |   9  |   -  |BackSp|
 * |------+------+------+------+------+------||------|------+------+------+------+------|
 * |      |      |      |      |      |      ||   *  |   4  |   5  |   6  |   +  |Enter |
Hold:
   Extra-Rt
 * |------+------+------+------+------+------||-------------+------+------+------+------|
 * | Ctrl |      |      |      |      |      ||   ,  |   1  |   2  |   3  |   .  | Ctrl |
 * `------+------+------+------+------+------||------+------+------+------+------+------.
		 |  GUI | Alt  |      |      ||      |      |   0  |   .  |
	         +------+------+      |      ||      |      +------+------+
Hold:  		               | LSft |CursLt||CursRt| RSft |
Single hit:		       |      |Space ||Space |      |
		               +------+------||------+------+
 */

/* Plover layer (http://opensteno.org)
This layer remains on until EXIT key is pressed or the keyboard is reconnected.
No other layers/modifiers to be used with it - it is self-sufficient.
All other STENO/PLOVER layers defind below implement the same map with minor variances:
	- TX Bolt protocol over COM port is used instead of acting as a regular keyboard.
        - NumBar keys are moved below the alpha-keys.

 * ,-----------------------------------------------------------------------------------.
 * | EXIT |   #  |   #  |   #  |   #  |   #  |   #  |   #  |   #  |   #  |   #  |   #  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | xxxx |   S  |   T  |   P  |   H  |   *  |   *  |   F  |   P  |   L  |   T  |   D  |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * | xxxx |   S  |   K  |   W  |   R  |   *  |   *  |   R  |   B  |   G  |   S  |   Z  |
 * +------+------+------+------+------+------+------+------+------+------+------+------+
		 | xxxx | xxxx |      |      ||      |      | xxxx| xxx  |
	         +------+------+      |      ||      |      +-----+------+
  		               |   A  |   O  ||   E  |   U  |
		               +------+------||------+------+
 */

[_MOUSEARROWS2] = LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
),
// The same as the one above, but the numbar moved down,
// and the CTRLs acting as O/E, ESC - as numbar, just want to try them in those positions,
// like in the compact steno boards I saw on the internet.
[_FKEYS2] = LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
),

/* Plover Layer via TX Bolt interface.
   The layout is the same as for Plover above, just different key codes
*/

[_NUMPAD2] = LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
 ),

/*  TX Bolt with the alpha rows moved up, numbar below them.
*/
[_BLANK2] = LAYOUT_ortho_5x12( \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, \
 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS \
 )


};

void keyboard_post_init_user(void) {
  // Customise these values to desired behaviour
//  debug_enable=false;
//  debug_matrix=false;
//  debug_keyboard=false;
  //debug_mouse=true;
}
layer_state_t layer_state_set_user(layer_state_t state) {
  return update_tri_layer_state(state, _MOUSEARROWS, _NUMPAD, _FKEYS);
}
bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  switch (keycode) {


     case NUMPAD:
      if (record->event.pressed) {
	layer_invert(_QWERTY);
	layer_invert(_BLANK);
      }
      return false;
      break;
/*
    case LTENTER:
      if (record->event.pressed) {
        layer_on(_MOUSEARROWS);
        update_tri_layer(_MOUSEARROWS, _NUMPAD, _FKEYS);
      } else {
        layer_off(_MOUSEARROWS);
        update_tri_layer(_MOUSEARROWS, _NUMPAD, _FKEYS);
       }
      return true;// false;
      break;

    case LTTAB:
      if (record->event.pressed) {
        layer_on(_NUMPAD);
        update_tri_layer(_MOUSEARROWS, _NUMPAD, _FKEYS);
      } else {
        layer_off(_NUMPAD);
        update_tri_layer(_MOUSEARROWS, _NUMPAD, _FKEYS);
      }
      return true;// 	false;
      break;
 */
     case QWERTY:
      if (record->event.pressed) {
        #ifdef AUDIO_ENABLE
          PLAY_NOTE_ARRAY(tone_qwerty, false, 0);
        #endif
        layer_off(_MOUSEARROWS);
        layer_off(_NUMPAD);
        layer_off(_FKEYS);
        layer_off(_ENTHIUM);
        layer_off(_BLANK);
        layer_off(_MOUSEARROWS2);
        layer_off(_FKEYS2);
        layer_on(_QWERTY);

        //persistent_default_layer_set(1UL<<_QWERTY);
        set_single_persistent_default_layer(_QWERTY);
      }
      return false;
      break;

    case PLOVER:
      if (record->event.pressed) {
        layer_off(_QWERTY);
        layer_off(_MOUSEARROWS);
        layer_off(_NUMPAD);
        layer_off(_FKEYS);
        layer_off(_ENTHIUM);
        layer_off(_BLANK);
        layer_on(_MOUSEARROWS2);

/*        if (!eeconfig_is_enabled()) {
            eeconfig_init();
        }
        keymap_config.raw = eeconfig_read_keymap();
        keymap_config.nkro = 1;
        eeconfig_update_keymap(keymap_config.raw);
      }*/
      return false;
      break;

    case PLOVER2:
      if (record->event.pressed) {
        #ifdef AUDIO_ENABLE
          stop_all_notes();
          PLAY_NOTE_ARRAY(tone_plover, false, 0);
        #endif
        layer_off(_MOUSEARROWS);
        layer_off(_NUMPAD);
        layer_off(_FKEYS);
        layer_off(_ENTHIUM);
        layer_off(_BLANK);
        layer_off(_NUMPAD2);
        layer_on(_FKEYS2);

/*         if (!eeconfig_is_enabled()) {
            eeconfig_init();
        }
        keymap_config.raw = eeconfig_read_keymap();
        keymap_config.nkro = 1;
        eeconfig_update_keymap(keymap_config.raw);
 */
      }
      return false;
      break;



     case EXT_PLV:
      if (record->event.pressed) {
        layer_off(_MOUSEARROWS2);
        layer_on(_QWERTY);
      }
      return false;
      break;

    case STENO_TXBOLT:
      if (record->event.pressed) {
        #ifdef AUDIO_ENABLE
          stop_all_notes();
          PLAY_NOTE_ARRAY(tone_plover, false, 0);
        #endif
        layer_off(_MOUSEARROWS);
        layer_off(_NUMPAD);
        layer_off(_FKEYS);
        layer_off(_ENTHIUM);
        layer_off(_BLANK);
        layer_off(_MOUSEARROWS2);
        layer_off(_BLANK2);
        layer_on(_NUMPAD2);
/*        if (!eeconfig_is_enabled()) {
            eeconfig_init();
        }
        keymap_config.raw = eeconfig_read_keymap();
        keymap_config.nkro = 1;
        eeconfig_update_keymap(keymap_config.raw); */
      }
      return false;
      break;

    case STENO_TXBOLT2:
      if (record->event.pressed) {
        #ifdef AUDIO_ENABLE
          stop_all_notes();
          PLAY_NOTE_ARRAY(tone_plover, false, 0);
        #endif
        layer_off(_MOUSEARROWS);
        layer_off(_NUMPAD);
        layer_off(_FKEYS);
        layer_off(_ENTHIUM);
        layer_off(_BLANK);
        layer_off(_MOUSEARROWS2);
        layer_off(_NUMPAD2);
        layer_on(_BLANK2);
/*        if (!eeconfig_is_enabled()) {
            eeconfig_init();
        }
        keymap_config.raw = eeconfig_read_keymap();
        keymap_config.nkro = 1;
        eeconfig_update_keymap(keymap_config.raw); */
      }
      return false;
      break;

     case EXT_PLV2:
      if (record->event.pressed) {
        #ifdef AUDIO_ENABLE
          PLAY_NOTE_ARRAY(tone_plover_gb, false, 0);
        #endif
        layer_off(_NUMPAD2);
        layer_off(_BLANK2);
        layer_on(_QWERTY);
      }
      return false;
      break;

 }
  return true;
}
    return true;
}
