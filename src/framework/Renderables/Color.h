//
// Created by Alessandro Mascolo on 23/06/24.
//

#ifndef PS2APP_COLOR_H
#define PS2APP_COLOR_H

#include <gsKit.h>

namespace Colors {
inline constexpr unsigned long White =
    GS_SETREG_RGBAQ(0xFF, 0xFF, 0xFF, 0x80, 0x00);
inline constexpr unsigned long Black = GS_SETREG_RGBAQ(0, 0, 0, 0x80, 0x00);
inline constexpr unsigned long TextureColor =
    GS_SETREG_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x00);
inline constexpr unsigned long BlueTrans =
    GS_SETREG_RGBAQ(0x00, 0x00, 0xFF, 0x40, 0x00);
inline constexpr unsigned long Red =
    GS_SETREG_RGBAQ(0xFF, 0x00, 0x00, 0x00, 0x00);
} // namespace Colors

#endif // PS2APP_COLOR_H
