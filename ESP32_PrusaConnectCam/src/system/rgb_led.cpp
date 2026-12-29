/**
   @file rgb_led.cpp

   @brief RGB status LED of the FiberPunk Sentry Pro

   Green (GPIO 33) is the system status LED, it blinks with the Wi-Fi state (sys_led).
   Blue (GPIO 32): Prusa Connect, the last upload or info was OK.
   Red (GPIO 15): error. The STA is configured and not connected for RGB_LED_WIFI_ERROR_TIMEOUT,
   the last capture of a photo failed, or the last upload or info to Prusa Connect failed.
   A missing token is not an error, the blue LED is off.
   All RGB LEDs are active low.

   @author Miroslav Pivovarsky
   Contact: miroslav.pivovarsky@gmail.com

   @bug: no know bug
*/

#include "rgb_led.h"

#if defined(ENABLE_RGB_STATUS_LED) && (true == ENABLE_RGB_STATUS_LED)

#include <WiFi.h>
#include "../wifi/wifi_mngt.h"
#include "../connect/connect.h"
#include "../camera/camera.h"

rgb_status_led rgb_led;

/**
 * @brief Construct a new rgb status led::rgb status led object
 *
 */
rgb_status_led::rgb_status_led() {
  wifiLostSince = 0;
  wifiLost = false;
}

/**
 * @brief Init red and blue LED. Called in setup(), after the boot, GPIO 15 is a strapping pin. Both LEDs off
 *
 */
void rgb_status_led::init() {
  pinMode(RGB_LED_RED_GPIO_NUM, OUTPUT);
  write(RGB_LED_RED_GPIO_NUM, false);
  pinMode(RGB_LED_BLUE_GPIO_NUM, OUTPUT);
  write(RGB_LED_BLUE_GPIO_NUM, false);
}

/**
 * @brief Write LED
 *
 * @param uint8_t - GPIO pin of the LED
 * @param bool - true = LED on
 */
void rgb_status_led::write(uint8_t i_pin, bool i_on) {
  digitalWrite(i_pin, (true == i_on) ? RGB_LED_ON_LEVEL : !RGB_LED_ON_LEVEL);
}

/**
 * @brief Turn the red LED on. Called before the restart after a failed init of the camera module
 *
 */
void rgb_status_led::setError() {
  write(RGB_LED_RED_GPIO_NUM, true);
}

/**
 * @brief Update blue and red LED from the Wi-Fi, camera and Prusa Connect state. Called from the photo task every TASK_PHOTO_SEND
 *
 */
void rgb_status_led::update() {
  unsigned long currentMillis = millis();
  bool error = false;

  /* Wi-Fi: the STA is configured and not connected for RGB_LED_WIFI_ERROR_TIMEOUT.
     Without a configured STA the module waits in the service AP mode, this is not an error */
  if ((true == SystemWifiMngt.GetkActifeWifiCfgFlag()) && (WL_CONNECTED != WiFi.status())) {
    if (false == wifiLost) {
      wifiLost = true;
      wifiLostSince = currentMillis;
    }
    if ((currentMillis - wifiLostSince) >= RGB_LED_WIFI_ERROR_TIMEOUT) {
      error = true;
    }
  } else {
    wifiLost = false;
  }

  /* camera: the last capture of a photo failed */
  if (true == SystemCamera.GetCameraCaptureFailed()) {
    error = true;
  }

  /* Prusa Connect: blue LED on when the last upload or info was OK.
     Without a token the blue LED is off, a missing token is not an error */
  bool connectOk = false;
  if (Connect.GetToken().length() > 0) {
    BackendTransferResult result = Connect.GetBackendTransferResult();
    connectOk = (BackendTransferOk == result);
    if (BackendTransferFailed == result) {
      error = true;
    }
  }

  write(RGB_LED_BLUE_GPIO_NUM, connectOk);
  write(RGB_LED_RED_GPIO_NUM, error);
}

#endif  // ENABLE_RGB_STATUS_LED

/* EOF */
