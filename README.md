# Color

`rgb(red, green, blue)` returns a lowercase `#rrggbb` string. Each component
is floored and clamped to 0–255. NaN raises an error.

The C implementation compiles directly into the importing application's ZX
image. Native and browser ZX runners execute the same implementation and need
no color provider or WebAssembly build. `rgb.ts` is its typed interface.

Native C consumers use `ziran_color.h` to run the same RGB formatting algorithm.
