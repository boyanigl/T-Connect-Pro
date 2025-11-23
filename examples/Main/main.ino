
#include <Arduino.h>
#include "Arduino_GFX_Library.h"
#include "pin_config.h"


void setup(void)
{
    Serial.begin(115200);
    Serial.println("Ciallo");

    ledcAttachPin(SCREEN_BL, 1);
    ledcSetup(1, 2000, 8);
    ledcWrite(1, 255);


}

void loop()
{
}