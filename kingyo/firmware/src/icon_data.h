// icon_data.h — tools/icons2h.py が art/new/icon/*.png から作る（手で直さない）
#pragma once
#include <stdint.h>
namespace kingyo {
struct PngIcon { const char* name; uint8_t w, h; const uint32_t* px; };
static const PngIcon PNG_ICONS[] = {
  {nullptr, 0, 0, nullptr}};
}  // namespace kingyo
