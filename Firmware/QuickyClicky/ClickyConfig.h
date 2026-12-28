#ifndef CLICKY_CONFIG_H
#define CLICKY_CONFIG_H

/* Quicky Clicky - CH552G, Windows, three keys.
 * ch55xduino pin numbers are port*10 + bit, NOT package pin numbers.
 * Existing PCB: SW1=P1.4, SW2=P1.5, SW3=P1.6, RGB=P1.7.
 * The 47k external pull-ups go to V33. Use INPUT, never INPUT_PULLUP.
 */
#define TOP_KEY_PIN       14
#define MIDDLE_KEY_PIN    15
#define BOTTOM_KEY_PIN    16
#define RGB_PIN           17
#define LED_COUNT         3

/* HID usage codes: C=0x06, V=0x19, Enter=0x28.
 * Modifier bits: Left Ctrl=0x01, Shift=0x02, Alt=0x04, Windows=0x08.
 * Combine modifiers with |. Each click sends ONE tap, even if held.
 */
#define TOP_MODIFIERS     0x01
#define TOP_USAGE         0x06
#define MIDDLE_MODIFIERS  0x01
#define MIDDLE_USAGE      0x19
#define BOTTOM_MODIFIERS  0x00
#define BOTTOM_USAGE      0x28

/* Keep exactly ONE palette line active. To change PCB theme, comment the
 * active line and uncomment either of the two alternatives, then upload.
 * Values are three RGB triples, one anchor color per LED at the start.
 */
#define CLICKY_PALETTE { {0,200,255}, {117,175,255}, {218,242,255} } // BLUE: glacier
// #define CLICKY_PALETTE { {152,85,255}, {255,85,184}, {53,217,255} } // PURPLE: nebula
// #define CLICKY_PALETTE { {255,72,0}, {255,154,32}, {255,225,173} } // RED: ember

#define RGB_BRIGHTNESS      48  // 0..255; default about 19% of full output
#define RGB_FRAME_MS        20  // 50 updates/sec, smooth ~15-second color cycle
#define DEBOUNCE_MS         8
#define MACRO_TAP_MS        30  // short pulse; no repeated copy/paste while held

/* SK6812MINI-E is normally GRB. If your exact LEDs swap red/green, set 0
 * and run the LED color test again. This changes wire order, not palette RGB.
 */
#define LED_WIRE_ORDER_GRB  1

/* Hold TOP/COPY while plugging in USB to enter the factory bootloader.
 * Requires a valid CH552 factory bootloader at 0x3800. Keep hardware D+
 * boot access available for recovery from damaged/non-running firmware.
 */
#define SOFTWARE_BOOT_ENTRY 1

/* Optional bench test: 1 cycles pure red/green/blue on all three LEDs.
 * Keep 0 for normal animation. Keyboard operation remains available.
 */
#define RGB_COLOR_TEST      0

#if RGB_BRIGHTNESS < 0 || RGB_BRIGHTNESS > 255
#error RGB_BRIGHTNESS must be between 0 and 255
#endif
#if LED_COUNT != 3 || RGB_PIN != 17
#error This build is wired for three LEDs on P1.7
#endif

#endif
