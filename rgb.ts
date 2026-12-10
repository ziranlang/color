import { native } from "ziran";

export const rgb: (red: number, green: number, blue: number) => string =
  native("color.rgb");
