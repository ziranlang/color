#include "../names.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  assert(zx_color_named("Green", 0) == 0x008000);
  assert(zx_color_named("RebeccaPurple", 1) == 0x663399);
  assert(zx_color_named("red4", 0) == -1);
  assert(zx_color_named("red4", 1) == 0x8b0000);
  assert(zx_color_named("light blue", 0) == -1);
  assert(zx_color_named("Light Blue", 1) == 0xadd8e6);
  assert(zx_color_named("gray50", 1) == 0x7f7f7f);
  assert(zx_color_named("grey100", 1) == 0xffffff);
  assert(zx_color_named("gray101", 1) == -1);
  assert(zx_color_named("invalid", 1) == -1);
  char name[100];
  while (fgets(name, sizeof name, stdin)) {
    name[strcspn(name, "\n")] = 0;
    printf("%d\n", zx_color_named(name, 1));
  }
}
