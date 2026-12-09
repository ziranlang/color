import { native } from "ziran/host";

export const rgb: (red: number, green: number, blue: number) => string =
  native("color.rgb");
