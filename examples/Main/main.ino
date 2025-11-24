
#include <Arduino.h>
#include "Arduino_GFX_Library.h"

#include "Types.h"
#include "pin_config.h"
#include "BootImage/BootImage.h"
#include "BootImage/BootImage_Cfg.h"


void setup(void)
{
    Serial.begin(115200);
    Serial.println("Starting Initializing");

    BootImage_InitializeDisplay();
    Serial.println("Display Initialized");

    /* Initialize drivers, applications, communications ... */


    
    delay(1000);   // visible for 1000 ms
    BootImage_fadeOut();
}

void loop()
{
}