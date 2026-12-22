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

static inline double zx_color_unit(double value) {
  return value - floor(value);
}

static inline double zx_color_clamp(double value) {
  return value < 0 ? 0 : value > 1 ? 1 : value;
}

static inline double zx_color_hue_channel(double low, double high, double hue) {
  hue = zx_color_unit(hue);
  if (hue < 1.0 / 6) {
    return low + (high - low) * hue * 6;
  }
  if (hue < 0.5) {
    return high;
  }
  if (hue < 2.0 / 3) {
    return low + (high - low) * (2.0 / 3 - hue) * 6;
  }
  return low;
}

/* Three coordinates in normalized RGB, YIQ, HLS or HSV order. */
enum {
  ZX_RGB_TO_YIQ,
  ZX_YIQ_TO_RGB,
  ZX_RGB_TO_HLS,
  ZX_HLS_TO_RGB,
  ZX_RGB_TO_HSV,
  ZX_HSV_TO_RGB
};

static inline int zx_color_convert(int mode, const double c[3], double result[3]) {
  if (mode < 0 || mode > ZX_HSV_TO_RGB) {
    return 0;
  }
  double a = c[0], b = c[1], d = c[2], x, y, z;
  if (mode == ZX_RGB_TO_YIQ) {
    x = 0.30 * a + 0.59 * b + 0.11 * d;
    y = 0.74 * (a - x) - 0.27 * (d - x);
    z = 0.48 * (a - x) + 0.41 * (d - x);
  } else if (mode == ZX_YIQ_TO_RGB) {
    x = zx_color_clamp(a + 0.9468822170900693 * b + 0.6235565819861433 * d);
    y = zx_color_clamp(a - 0.27478764629897834 * b - 0.6356910791873801 * d);
    z = zx_color_clamp(a - 1.1085450346420322 * b + 1.7090069284064666 * d);
  } else if (mode == ZX_RGB_TO_HLS || mode == ZX_RGB_TO_HSV) {
    double high = b > a ? b : a, low = b < a ? b : a;
    high = d > high ? d : high;
    low = d < low ? d : low;
    double range = high - low;
    y = mode == ZX_RGB_TO_HLS ? (high + low) / 2 : high;
    x = z = 0;
    if (range != 0) {
      z = mode == ZX_RGB_TO_HSV ? range / high
          : y <= 0.5            ? range / (high + low)
                                : range / (2 - high - low);
      double rc = (high - a) / range, gc = (high - b) / range;
      double bc = (high - d) / range;
      x = zx_color_unit((a == high   ? bc - gc
                         : b == high ? 2 + rc - bc
                                     : 4 + gc - rc) /
                        6);
    }
    if (mode == ZX_RGB_TO_HSV) {
      double swap = y;
      y = z;
      z = swap;
    }
  } else if (mode == ZX_HLS_TO_RGB) {
    if (d == 0) {
      x = y = z = b;
    } else {
      double high = b <= 0.5 ? b * (1 + d) : b + d - b * d;
      double low = 2 * b - high;
      x = zx_color_hue_channel(low, high, a + 1.0 / 3);
      y = zx_color_hue_channel(low, high, a);
      z = zx_color_hue_channel(low, high, a - 1.0 / 3);
    }
  } else {
    if (b == 0) {
      x = y = z = d;
    } else {
      /* Truncate the hue sector toward zero. */
      if (!isfinite(a * 6)) {
        return 0;
      }
      double sector = trunc(a * 6), fraction = a * 6 - sector;
      int index = (int)fmod(sector, 6);
      if (index < 0) {
        index += 6;
      }
      double p = d * (1 - b), q = d * (1 - b * fraction);
      double t = d * (1 - b * (1 - fraction));
      x = index == 0 || index == 5 ? d : index == 1 ? q : index == 4 ? t : p;
      y = index == 1 || index == 2 ? d : index == 0 ? t : index == 3 ? q : p;
      z = index == 3 || index == 4 ? d : index == 2 ? t : index == 5 ? q : p;
    }
  }
  result[0] = x;
  result[1] = y;
  result[2] = z;
  return 1;
}

#endif
