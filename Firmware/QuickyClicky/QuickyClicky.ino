/* Quicky Clicky firmware - Windows Copy / Paste / Enter.
 * Build with ch55xduino 0.0.26, CH552, 16MHz internal,
 * USER CODE w/148B USB RAM, USB upload, P3.6 (D+) pull-up boot pin.
 */
#include <Arduino.h>
#include <WS2812.h>
#include "ClickyConfig.h"
#include "src/userUsbHidKeyboard/USBHIDKeyboard.h"
#include "src/userUsbHidKeyboard/USBhandler.h"

#ifndef USER_USB_RAM
#error Select USER CODE w/148B USB RAM in Tools > USB Settings
#endif
#if USER_USB_RAM != 148
#error This sketch is tested with 148 bytes of USB RAM
#endif
#if !defined(CH552) || F_CPU != 16000000L
#error Select CH552 Board and 16 MHz internal
#endif

extern volatile __xdata uint8_t UpPoint1_Busy;
extern __xdata uint8_t HIDKey[8];
uint8_t USB_EP1_send(void);

const __code uint8_t keyPins[3] = {TOP_KEY_PIN, MIDDLE_KEY_PIN, BOTTOM_KEY_PIN};
const __code uint8_t keyModifiers[3] = {TOP_MODIFIERS, MIDDLE_MODIFIERS, BOTTOM_MODIFIERS};
const __code uint8_t keyUsages[3] = {TOP_USAGE, MIDDLE_USAGE, BOTTOM_USAGE};
const __code uint8_t palette[3][3] = CLICKY_PALETTE;

__xdata uint8_t ledBytes[9];
__xdata uint8_t stableKeys[3];
__xdata uint8_t sampledKeys[3];
__xdata uint32_t keyChangedAt[3];
__xdata uint8_t keyGlow[3];

/* Queue whole taps, rather than sharing a held Ctrl between physical keys.
 * This preserves separate Copy, Paste and Enter actions on overlapping presses.
 */
#define QUEUE_SIZE 16
__xdata uint8_t tapQueue[QUEUE_SIZE];
__xdata uint8_t queueRead = 0;
__xdata uint8_t queueWrite = 0;
__xdata uint8_t tapState = 0; // 0 idle, 1 key down, 2 waiting for release ACK
__xdata uint32_t tapStarted = 0;
__xdata uint8_t releaseNeeded = 1;
__xdata uint8_t wasReady = 0;
__xdata uint8_t ledsWereLit = 0;
__xdata uint32_t lastFrameAt = 0;
__xdata uint32_t lightingStarted = 0;
__xdata uint16_t animationPhase = 0;

static void showLeds(void) {
  neopixel_show_P1_7(ledBytes, sizeof(ledBytes));
  // Next frame is 20ms away, comfortably longer than LED reset/latch time.
}

static void clearLeds(void) {
  uint8_t i;
  for (i = 0; i < sizeof(ledBytes); ++i) ledBytes[i] = 0;
  showLeds();
  ledsWereLit = 0;
}

static void enterBootloader(void) {
  // No keyboard reports have been sent: checked before initializing USB HID.
  clearLeds();
  USB_INT_EN = 0;
  USB_CTRL = 0;
  EA = 0;
  delayMicroseconds(50000);
  delayMicroseconds(50000);
  __asm__("lcall #0x3800");
  while (1) { }
}

static void queueTap(uint8_t key) {
  uint8_t next = (queueWrite + 1) & (QUEUE_SIZE - 1);
  if (next != queueRead) {
    tapQueue[queueWrite] = key;
    queueWrite = next;
  }
  // Bounded queue: deliberately drop newest event if host is too slow.
}

static void scanKeys(uint32_t now, uint8_t ready) {
  uint8_t i;
  for (i = 0; i < 3; ++i) {
    uint8_t down = (digitalRead(keyPins[i]) == LOW);
    if (down != sampledKeys[i]) {
      sampledKeys[i] = down;
      keyChangedAt[i] = now;
    }
    if (down != stableKeys[i] && (uint32_t)(now - keyChangedAt[i]) >= DEBOUNCE_MS) {
      stableKeys[i] = down;
      if (down && ready) {
        queueTap(i);
        keyGlow[i] = 192;
      }
    }
  }
}

static uint8_t sendTapReport(uint8_t modifiers, uint8_t usage) {
  uint8_t i;
  // Avoid the upstream API's blocking wait: only call when endpoint is free.
  if (UpPoint1_Busy || !UsbConfig || usbSuspended) return 0;
  for (i = 0; i < 8; ++i) HIDKey[i] = 0;
  HIDKey[0] = modifiers;
  HIDKey[2] = usage;
  return USB_EP1_send();
}

static void serviceTaps(uint32_t now, uint8_t ready) {
  uint8_t key;
  if (!ready) {
    queueRead = queueWrite = 0;
    tapState = 0;
    releaseNeeded = 1;
    return;
  }
  if (releaseNeeded) {
    if (sendTapReport(0, 0)) {
      releaseNeeded = 0;
      tapState = 2;
    }
    return;
  }
  if (tapState == 1) {
    if ((uint32_t)(now - tapStarted) >= MACRO_TAP_MS && sendTapReport(0, 0)) tapState = 2;
    return;
  }
  if (tapState == 2) {
    if (UpPoint1_Busy) return;
    tapState = 0;
  }
  if (!UpPoint1_Busy && queueRead != queueWrite) {
    key = tapQueue[queueRead];
    if (sendTapReport(keyModifiers[key], keyUsages[key])) {
      queueRead = (queueRead + 1) & (QUEUE_SIZE - 1);
      tapStarted = now;
      tapState = 1;
    }
  }
}

static uint8_t interpolatedChannel(uint8_t a, uint8_t b, uint8_t fraction) {
  return (uint8_t)(((uint16_t)a * (256U - fraction) + (uint16_t)b * fraction) >> 8);
}

static void animate(uint32_t now, uint8_t ready) {
  uint8_t led, channel, values[3];
  uint8_t level = RGB_BRIGHTNESS;
  uint16_t position;
  if (!ready) {
    if (ledsWereLit) clearLeds();
    return;
  }
  if ((uint32_t)(now - lastFrameAt) < RGB_FRAME_MS) return;
  lastFrameAt = now;
  if ((uint32_t)(now - lightingStarted) < 750UL) {
    level = (uint8_t)(((uint32_t)RGB_BRIGHTNESS * (now - lightingStarted)) / 750UL);
  }
  for (led = 0; led < 3; ++led) {
    uint8_t segment, next, blend;
    position = animationPhase + (uint16_t)led * 256U;
    if (position >= 768U) position -= 768U;
    segment = (uint8_t)(position >> 8);
    next = (segment == 2) ? 0 : segment + 1;
    blend = (uint8_t)position;
    for (channel = 0; channel < 3; ++channel) {
      uint8_t value = interpolatedChannel(palette[segment][channel], palette[next][channel], blend);
#if RGB_COLOR_TEST
      value = (channel == (uint8_t)((now / 1500UL) % 3UL)) ? 255 : 0;
#else
      // Fade toward white on a click, then smoothly return to the gradient.
      value = interpolatedChannel(value, 255, keyGlow[led]);
#endif
      values[channel] = (uint8_t)(((uint16_t)value * level) / 255U);
    }
#if LED_WIRE_ORDER_GRB
    set_pixel_for_GRB_LED(ledBytes, led, values[0], values[1], values[2]);
#else
    set_pixel_for_RGB_LED(ledBytes, led, values[0], values[1], values[2]);
#endif
    if (keyGlow[led] > 6) keyGlow[led] -= 6;
    else keyGlow[led] = 0;
  }
  showLeds();
  ledsWereLit = 1;
  if (++animationPhase >= 768U) animationPhase = 0;
}

void setup(void) {
  uint8_t i;
  pinMode(RGB_PIN, OUTPUT);
  digitalWrite(RGB_PIN, LOW);
  for (i = 0; i < 3; ++i) pinMode(keyPins[i], INPUT);
  clearLeds();
  delay(30); // allow external key inputs to settle before startup boot check
#if SOFTWARE_BOOT_ENTRY
  if (digitalRead(TOP_KEY_PIN) == LOW) {
    delay(20);
    if (digitalRead(TOP_KEY_PIN) == LOW) enterBootloader();
  }
#endif
  // Keys held during normal connection must be released before sending a tap.
  for (i = 0; i < 3; ++i) {
    sampledKeys[i] = stableKeys[i] = (digitalRead(keyPins[i]) == LOW);
    keyChangedAt[i] = millis();
    keyGlow[i] = 0;
  }
  USBInit();
}

void loop(void) {
  uint32_t now = millis();
  uint8_t ready = (UsbConfig != 0 && !usbSuspended);
  if (ready && !wasReady) {
    lightingStarted = now;
    releaseNeeded = 1;
    queueRead = queueWrite = 0;
  }
  wasReady = ready;
  scanKeys(now, ready);
  serviceTaps(now, ready);
  animate(now, ready);
}
