#ifndef BOOTIMAGE_CFG_H
#define BOOTIMAGE_CFG_H


/* Count of preload images */
#define N_IMAGES 1
#define SIZE_IMAGE  (106560)

/* declarations of images to boot */
extern const uint16 firstImage[SIZE_IMAGE];
extern const uint16* Bootimage_list[N_IMAGES];
#endif