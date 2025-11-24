#ifndef BOOTIMAGE_CFG_H
#define BOOTIMAGE_CFG_H

#include "pin_config.h"

//USER MANUAL ADJUSTABLE
#define FADE_TIME_MS 1500  // fade time in milliseconds
#define STEPS        1000u  // number of steps for fade, for SMOOTHNESS set higher but <= 65535

/* Count of preload images */
#define N_IMAGES 3
#define CURRENT_IMAGE_ID 0
#define SIZE_IMAGE  ((SCREEN_WIDTH) *(SCREEN_HEIGHT))  // size of one image in pixels

// LEDC (PWM) config
#define BL_CHANNEL 1
#define BL_FREQ    2000  // 2 kHz
#define BL_RES     10     // 10-bit resolution§
#define MAX_DUTY   ((1 << BL_RES) - 1)

/* declarations of images to boot */
extern const uint16 firstImage[SIZE_IMAGE];
extern const uint16* Bootimage_list[N_IMAGES];
#endif