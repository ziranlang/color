#include "ziran_color.h"
#include <ziran_value.h>

zx_value zx_color_rgb(double red, double green, double blue) {
  char text[8];
  if (!zx_color_rgb_format(text, red, green, blue)) {
    zxv_throw(zxv_string("invalid array index"));
  }
  return zxv_string(text);
}
