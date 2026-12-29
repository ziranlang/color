# Changelog

## Unreleased

- Resolve CSS and desktop color names, including numbered X11 shades.

- Compare RGB channels directly when converting to HLS and HSV, as Python orders NaN.

- Share RGB, YIQ, HLS and HSV conversions through the C99 color header.

- Declare BSD-3-Clause in the package manifest and include the license in the package.

- Compile RGB conversion directly into portable ZX for native and browser
  runners, including clamping and hexadecimal formatting.
