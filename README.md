# Color

`rgb(red, green, blue)` returns a lowercase `#rrggbb` string. Each component
is floored and clamped to 0–255. NaN raises an error.

The C implementation compiles directly into the importing application's ZX
image. Native and browser ZX runners execute the same implementation and need
no color provider or WebAssembly build. `rgb.ts` is its typed interface.

Native C consumers use `ziran_color.h` to run the same RGB formatting algorithm.

`names.h` exposes `zx_color_named(name, desktop)` for shared C99/ZX callers.
The result is packed RGB, or -1 for an unknown name. Desktop mode also
accepts spaces and numbered X11 shades. The CSS and 3D renderers share the
SDK’s BSD-3-Clause CSS Color 4 table. Additional desktop RGB values come
from the X.Org rgb.txt 1.3 palette, checked against GTK 3’s color parser.
Lookup uses no display, GLib, locale or system color file at runtime.
