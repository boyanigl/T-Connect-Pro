#include <Arduino.h>
#include "Arduino_GFX_Library.h"

/* User Libraries */
#include "Types.h"
#include "pin_config.h"
#include "BootImage.h"
#include "BootImage_Cfg.h"

Arduino_DataBus *busScreen = new Arduino_HWSPI(
    SCREEN_DC /* DC */, SCREEN_CS /* CS */, SCREEN_SCLK /* SCK */,
    SCREEN_MOSI /* MOSI */, SCREEN_MISO /* MISO */);

Arduino_GFX *bootImage = new Arduino_ST7796(
    busScreen, SCREEN_RST /* RST */, 0 /* rotation */, true /* IPS */,
    SCREEN_WIDTH /* width */, SCREEN_HEIGHT /* height */,
    49 /* col offset 1 */, 0 /* row offset 1 */, 0 /* col_offset2 */, 0 /* row_offset2 */);

void setBacklightDuty(uint16 duty) {
    if (duty > MAX_DUTY) {
        duty = MAX_DUTY;
    }
    ledcWrite(BL_CHANNEL, duty);
}

void backlightFade(uint16 start, uint16 end, uint16 duration_ms) {

    int delta = (int)end - (int)start;
    uint32 stepDelay = duration_ms / STEPS;

    for (int i = 0; i <= STEPS; i++) {
        uint16 duty = start + (delta * i) / STEPS; // linear interpolation
        ledcWrite(BL_CHANNEL, duty);
        delay(stepDelay);
    }
}

void BootImage_fadeIn() {
    backlightFade(0, MAX_DUTY, FADE_TIME_MS);  // 0 to max in FADE_TIME_MS
}

void BootImage_fadeOut() {
    backlightFade(MAX_DUTY, 0, FADE_TIME_MS);  // max → 0 in FADE_TIME_MS
}

/* Interface for initialization and prepare the image for displaying*/
bool BootImage_InitializeDisplay(){
    Serial.println("Starting initializing of the display...");

    // Set backlight pin as output
    pinMode(SCREEN_BL, OUTPUT);
    
    // configure LEDC PWM for ESP32-S3
    ledcAttachPin(SCREEN_BL, BL_CHANNEL);
    ledcSetup(BL_CHANNEL, BL_FREQ, BL_RES);  // 2kHz, 8-bit PWM
    
    // Set backlight brightness to minimum
    setBacklightDuty(0);

    // Point image pointer to the first image
    uint16 * firstImagePtr = (uint16 *)Bootimage_list[CURRENT_IMAGE_ID];

    /* Initialize via Arduino_HWSPI the register dedicated for the communication */
    if(!bootImage->begin()){
        return false;
    };

    bootImage->fillScreen(BLACK);


    bootImage->draw16bitRGBBitmap(0,0,firstImagePtr,SCREEN_WIDTH,SCREEN_HEIGHT);


    // Fade in  and hold
    BootImage_fadeIn();   // fade in FADE_TIME_MS ms

    return true;
}

