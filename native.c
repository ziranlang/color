#include "zx/runtime.h"

#include <math.h>

static ZxValue rgb(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)self;
  static const char digits[] = "0123456789abcdef";
  char text[8] = "#";
  for (size_t i = 0; i < 3; i++) {
    double component = zx_check_number(args, count, i, "color.rgb");
    if (isnan(component)) {
      zx_error("invalid array index");
    }
    unsigned byte = (unsigned)fmax(0, fmin(255, floor(component)));
    text[1 + i * 2] = digits[byte >> 4];
    text[2 + i * 2] = digits[byte & 15];
  }
  return zx_utf8(r, text);
}

void zx_color_register(ZxRuntime *r, void *platform) {
  (void)platform;
  zx_register_native(r, "color.rgb", rgb);
}
