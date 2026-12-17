# Deki Camera

Abstract camera interface for the Deki Engine. Defines `IDekiCamera`: on, off, and the newest picture.

This package contains no driver of its own. A platform integration package (for example `deki-esp32-integration`) registers the concrete one.

Part of [Deki Engine](https://github.com/dekiengine/deki-engine).

## Use

```cpp
#include <Camera.h>

// Null on a device without a camera
DekiCamera::IDekiCamera* camera = DekiCamera::Camera::GetCurrent();
if (camera && camera->Start())
{
    // Every now and then: the newest picture, or nothing yet
    const std::span<const uint16_t> picture = camera->Take();
    ...
    camera->Stop();
}
```

Pictures are RGB565, `GetWidth()` by `GetHeight()`. `ToGrey` gives their brightness, which [deki-qr](https://github.com/dekiengine/deki-qr) reads codes from.

The camera takes pictures only between `Start` and `Stop`. The package keeps none and sends none anywhere: what a game does with them is up to it, so say on the screen when the camera is on.

## Drivers

| Device | Sensor | In |
|---|---|---|
| ESP32-P4, over MIPI-CSI | SC2336, 1024x600 at 30 pictures a second | `deki-esp32-integration`, started by an *ESP32 Camera* step in the boot scene |

## Namespace

Types live in `DekiCamera`.

## Install

From Deki 0.70: Package Manager in the Deki Editor, or `DekiEditor --packages-add deki-camera <project>`.

## Community

Questions, ideas and what you made with Deki: [the Deki Discord](https://dekiengine.com/discord/).

## License

Apache 2.0. See [LICENSE](LICENSE).
