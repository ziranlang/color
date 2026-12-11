#include <math.h>
#include <ziran_value.h>

zx_value zx_color_rgb(double red, double green, double blue) {
  static const char digits[] = "0123456789abcdef";
  double components[3] = {red, green, blue};
  char text[8] = "#";
  for (int i = 0; i < 3; i++) {
    double component = components[i];
    if (component != component) {
      zxv_throw(zxv_string("invalid array index"));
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
  return zxv_string(text);
}
