/**
   @file module_FIBERPUNK_SENTRY_PRO.h

   @brief Definition of the FiberPunk Sentry Pro module (AI Thinker ESP32-CAM pinout with changes)

   @author Miroslav Pivovarsky
   Contact: miroslav.pivovarsky@gmail.com

   https://github.com/fiberpunk1/SentryPro


   Board configuration in the arduino IDE 2.3.2
   Tools -> Board -> ESP32 Arduino -> AI Thinker ESP32-CAM
   Tools -> CPU Frequency -> 240MHz (WiFi/BT)
   Tools -> Core debug level -> None
   Tools -> Flash frequency -> 80MHz
   Tools -> Flash Mode -> DIO
   Tools -> Partition scheme -> Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)

   @bug: no know bug

*/

#pragma once

#include "../../mcu_cfg.h"

#ifdef FIBERPUNK_SENTRY_PRO

/* --------------- CAMERA CFG -------------------*/
#define PWDN_GPIO_NUM               -1      ///< Power down control pin. Not connected, GPIO 32 is the blue LED
#define RESET_GPIO_NUM              -1      ///< Reset control pin
#define XCLK_GPIO_NUM                0      ///< External clock pin
#define SIOD_GPIO_NUM               26      ///< SCCB: SI/O data pin
#define SIOC_GPIO_NUM               27      ///< SCCB: SI/O control pin
#define Y9_GPIO_NUM                 35      ///< SCCB: Y9 pin
#define Y8_GPIO_NUM                 34      ///< SCCB: Y8 pin
#define Y7_GPIO_NUM                 39      ///< SCCB: Y7 pin
#define Y6_GPIO_NUM                 36      ///< SCCB: Y6 pin
#define Y5_GPIO_NUM                 21      ///< SCCB: Y5 pin
#define Y4_GPIO_NUM                 19      ///< SCCB: Y4 pin
#define Y3_GPIO_NUM                 18      ///< SCCB: Y3 pin
#define Y2_GPIO_NUM                  5      ///< SCCB: Y2 pin
#define VSYNC_GPIO_NUM              25      ///< Vertical sync pin
#define HREF_GPIO_NUM               23      ///< Line sync pin
#define PCLK_GPIO_NUM               22      ///< Pixel clock pin

/* ------------------ MCU CFG  ------------------*/
#define BOARD_NAME                  F("FiberPunk Sentry Pro") ///< Board name
#define ENABLE_BROWN_OUT_DETECTION  true   ///< Enable brown out detection
#define ENABLE_PSRAM                true   ///< Enable PSRAM

/* --------------- OTA UPDATE CFG  --------------*/
#define OTA_UPDATE_FW_FILE          PSTR("FIBERPUNK_SENTRY_PRO.bin") ///< OTA update firmware file name
#define FW_STATUS_LED_PIN           4      ///< GPIO pin for status FW update LED
#define FW_STATUS_LED_LEVEL_ON      HIGH   ///< GPIO pin level for status LED ON

/* --------------- FLASH LED CFG  ---------------*/
#define ENABLE_CAMERA_FLASH         false   ///< Enable camera flash function. The board has no flash LED
#define CAMERA_FLASH_DIGITAL_CTRL   false   ///< Enable camera flash digital control
#define CAMERA_FLASH_PWM_CTRL       false   ///< Enable camera flash PWM control
#define CAMERA_FLASH_NEOPIXEL       false   ///< Enable camera flash NeoPixel control
#define FLASH_GPIO_NUM              4       ///< Flash control pin
#define FLASH_NEOPIXEL_LED_PIN      -1      ///< External flash control pin. RGB LED NeoPixel
#define FLASH_OFF_STATUS            0       ///< PWM intensity LED for OFF. 0-2^FLASH_PWM_RESOLUTION = 0-255
#define FLASH_ON_STATUS             205     ///< PWM intensity LED for ON. limitation to 80%. 2^FLASH_PWM_RESOLUTION * 0.8% = 204
#define FLASH_PWM_FREQ              2000    ///< frequency of pwm [240MHz / (100 prescale * pwm cycles)] = frequency
#define FLASH_PWM_CHANNEL           0       ///< channel 0
#define FLASH_PWM_RESOLUTION        8       ///< range 1-20bit. 8bit = 0-255 range

/* --------------- SD CARD CFG  ---------------*/
#define ENABLE_SD_CARD              false   ///< Enable SD card function. Disabled, GPIO 15 (SD CMD) is the red LED
#define ENABLE_SD_CARD_HOTPLUG      false   ///< SD card hotplug. ESP32: false, SD card init during runtime breaks the camera
#define SD_PIN_CLK                  14      ///< GPIO pin for SD card clock
#define SD_PIN_CMD                  15      ///< GPIO pin for SD card command
#define SD_PIN_DATA0                2       ///< GPIO pin for SD card data 0

/* ---------- RESET CFG CONFIGURATION  ----------*/
#define CFG_RESET_PIN               12      ///< GPIO 12 is for reset CFG to default
#define CFG_RESET_LED_PIN           4       ///< GPIO for indication of reset CFG
#define CFG_RESET_LED_LEVEL_ON      HIGH    ///< GPIO pin level for status LED ON

/* -------------- STATUS LED CFG ----------------*/
#define STATUS_LED_ENABLE           true    ///< enable/disable status LED
#define STATUS_LED_GPIO_NUM         33      ///< GPIO pin for status LED
#define STATUS_LED_OFF_PIN_LEVEL    HIGH    ///< GPIO pin level for status LED OFF. RGB LEDs are active low, GPIO 33 is the green LED

/* -------------- DHT SENSOR CFG ----------------*/
#define DHT_SENSOR_ENABLE           true   ///< enable/disable DHT sensor
#define DHT_SENSOR_PIN              13      ///< GPIO pin for DHT sensor

/* -------------- RGB LED CFG -------------------*/
#define RGB_LED_RED_GPIO_NUM        15      ///< GPIO pin for red LED, active low
#define RGB_LED_GREEN_GPIO_NUM      33      ///< GPIO pin for green LED, active low. Used as the status LED
#define RGB_LED_BLUE_GPIO_NUM       32      ///< GPIO pin for blue LED, active low
#define RGB_LED_ON_LEVEL            LOW     ///< GPIO pin level for RGB LED ON
#define ENABLE_RGB_STATUS_LED       true    ///< enable RGB status LED: green = Wi-Fi (status LED), blue = Prusa Connect OK, red = error
#define RGB_LED_WIFI_ERROR_TIMEOUT  60000   ///< STA configured and not connected for this time = error, red LED on [ms]

#endif  // FIBERPUNK_SENTRY_PRO
/* EOF */