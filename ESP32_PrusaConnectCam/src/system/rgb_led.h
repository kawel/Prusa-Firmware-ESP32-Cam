/**
   @file rgb_led.h

   @brief RGB status LED of the FiberPunk Sentry Pro

   @author Miroslav Pivovarsky
   Contact: miroslav.pivovarsky@gmail.com

   @bug: no know bug
*/

#pragma once

#include <Arduino.h>
#include "../../mcu_cfg.h"
#include "../boards/module_templates.h"

#if defined(ENABLE_RGB_STATUS_LED) && (true == ENABLE_RGB_STATUS_LED)

class rgb_status_led {
  private:
    unsigned long wifiLostSince;    ///< time when the STA connection was lost, or the start when the STA is not connected since the start [ms]
    bool wifiLost;                  ///< the STA is configured and not connected

    void write(uint8_t, bool);

  public:
    rgb_status_led();
    ~rgb_status_led(){};

    void init();
    void update();
    void setError();
};

extern rgb_status_led rgb_led;

#endif  // ENABLE_RGB_STATUS_LED

/* EOF */
