#pragma once

#include "IDekiCamera.h"
#include "DekiCameraPackage.h"

#include <cstdint>
#include <span>

namespace DekiCamera
{

/// Holds the one active camera driver.
class DEKI_CAMERA_API Camera
{
public:
    static void SetCurrent(IDekiCamera* driver);

    /// Null on a device without a camera, or with none plugged in: a game
    /// hides what needs one.
    static IDekiCamera* GetCurrent();
};

/// How bright each pixel of `rgb565` is, 0 to 255, into `grey`, which has to
/// be as long. Green alone, which is most of what makes a colour bright and
/// has the most bits: enough to read a code with.
DEKI_CAMERA_API void ToGrey(std::span<const uint16_t> rgb565, std::span<uint8_t> grey);

}  // namespace DekiCamera
