#include <Arduino.h>
#include "Arduino_GFX_Library.h"

#include "Types.h"
#include "pin_config.h"
#include "BootImage_Cfg.h"

Arduino_DataBus *busScreen = new Arduino_HWSPI(
    SCREEN_DC /* DC */, SCREEN_CS /* CS */, SCREEN_SCLK /* SCK */,
    SCREEN_MOSI /* MOSI */, SCREEN_MISO /* MISO */);

Arduino_GFX *bootImage = new Arduino_ST7796(
    busScreen, SCREEN_RST /* RST */, 0 /* rotation */, true /* IPS */,
    SCREEN_WIDTH /* width */, SCREEN_HEIGHT /* height */,
    49 /* col offset 1 */, 0 /* row offset 1 */, 0 /* col_offset2 */, 0 /* row_offset2 */);


bool BootImage_InitializeDIsplay(){
    uint16 * firstImagePtr = (uint16 *)Bootimage_list[0];

    /* Initialize via Arduino_HWSPI the register dedicated for the communication */
    if(!bootImage->begin()){
        return false;
    };

    bootImage->fillScreen(BLACK);


    bootImage->draw16bitBeRGBBitmap(0,0,firstImagePtr,SCREEN_WIDTH,SCREEN_HEIGHT);

    delay(3000);
}

