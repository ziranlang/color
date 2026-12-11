import { zx_color_rgb } from "./rgb.c";

export const rgb = zx_color_rgb as (red: number, green: number, blue: number) => string;
