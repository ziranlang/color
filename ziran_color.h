#ifndef ZIRAN_COLOR_H
#define ZIRAN_COLOR_H

#include <math.h>

/* Shared C algorithm for portable ZX and C consumers. Returns zero for NaN. */
static inline int zx_color_rgb_format(char *text, double red, double green,
                                      double blue) {
  static const char digits[] = "0123456789abcdef";
  double components[3] = {red, green, blue};
  text[0] = '#';
  for (int i = 0; i < 3; i++) {
    double component = components[i];
    if (component != component) {
      return 0;
    }
    component = floor(component);
    if (component < 0) {
      component = 0;
    } else if (component > 255) {
      component = 255;
    }
    unsigned int byte = (unsigned int)component;
    text[1 + i * 2] = digits[byte >> 4];
    text[2 + i * 2] = digits[byte & 15];
  }
  text[7] = 0;
  return 1;
}

#endif
