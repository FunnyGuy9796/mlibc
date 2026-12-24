#ifndef FBINFO_H
#define FBINFO_H
#include <stdint.h>

struct fb_info {
    uint32_t width, height;
    uint32_t pitch;
    uint32_t bpp;
    uint8_t red_shift, green_shift, blue_shift, reserved;
};

#endif