#pragma once

#include <deki/providers/IPackage.h>

#include <cstdint>
#include <span>

namespace DekiCamera
{

/// A camera: on, off, and the newest picture.
///
/// It is off until Start and takes no pictures then. Start, Take and Stop are
/// called from one thread, the game's or one of its own.
///
/// The platform integration package implements it, and registers its driver
/// with Camera::SetCurrent() once the board's boot scene has found a sensor.
class IDekiCamera : public Deki::IPackage
{
public:
    const char* GetPackageCategory() const override { return "camera"; }

    /// Turns the camera on. Its first pictures come a moment later, and take
    /// about a second to settle on the light. False when it does not start;
    /// GetLastError says why.
    virtual bool Start() = 0;

    /// Turns it off and gives its memory back. Safe to call when it is off.
    virtual void Stop() = 0;

    virtual bool IsRunning() const = 0;

    /// The size of its pictures, also while it is off.
    virtual int GetWidth() const = 0;
    virtual int GetHeight() const = 0;

    /// The newest picture not taken before, in RGB565, rows one after another
    /// with no gap. Empty when there is none yet; it does not wait for one.
    /// It stays as it is until the next Take or Stop.
    virtual std::span<const uint16_t> Take() = 0;
};

}  // namespace DekiCamera
