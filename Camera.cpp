#include "Camera.h"

#include <algorithm>

namespace DekiCamera
{

namespace
{
IDekiCamera* s_Current = nullptr;
}

void Camera::SetCurrent(IDekiCamera* driver)
{
    s_Current = driver;
}

IDekiCamera* Camera::GetCurrent()
{
    return s_Current;
}

void ToGrey(std::span<const uint16_t> rgb565, std::span<uint8_t> grey)
{
    std::ranges::transform(rgb565.first(std::min(rgb565.size(), grey.size())), grey.begin(),
                           [](uint16_t pixel)
                           {
                               const int green = pixel >> 5 & 0x3F;
                               return static_cast<uint8_t>(green << 2 | green >> 4);
                           });
}

}  // namespace DekiCamera
