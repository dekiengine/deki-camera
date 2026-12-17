// Package entry point of deki-camera.
#include "DekiCameraPackage.h"
#include "Camera.h"
#include <deki/interop/Plugin.h>
#include <deki/LogSystem.h>

extern void DekiCameraRegisterComponents();
extern int DekiCameraGetAutoComponentCount();
extern const Deki::ComponentMeta* DekiCameraGetAutoComponentMeta(int index);

namespace DekiCamera
{

static bool s_CameraRegistered = false;

}  // namespace DekiCamera
// The exports below are C symbols at global scope; the package's own
// registration helpers and statics live in its namespace.
using namespace DekiCamera;

extern "C"
{
    DEKI_CAMERA_API int DekiCameraEnsureRegistered()
    {
#ifdef DEKI_EDITOR
        if (s_CameraRegistered)
        {
            return ::DekiCameraGetAutoComponentCount();
        }
        s_CameraRegistered = true;
        ::DekiCameraRegisterComponents();
        return ::DekiCameraGetAutoComponentCount();
#else
        return 0;
#endif
    }

    DEKI_PLUGIN_API const char* DekiPluginGetName()
    {
        return "Deki Camera Package";
    }
    DEKI_PLUGIN_API const char* DekiPluginGetVersion()
    {
#ifdef DEKI_PACKAGE_VERSION
        return DEKI_PACKAGE_VERSION;
#else
        return "0.0.0-dev";
#endif
    }

    DEKI_PLUGIN_API int DekiPluginInit()
    {
        return 0;
    }

    DEKI_PLUGIN_API void DekiPluginShutdown()
    {
        // The driver goes with the package that owns it: no pointer to it stays
        DekiCamera::Camera::SetCurrent(nullptr);
        s_CameraRegistered = false;
    }

#ifdef DEKI_EDITOR
    DEKI_PLUGIN_API int DekiPluginGetComponentCount()
    {
        return ::DekiCameraGetAutoComponentCount();
    }
    DEKI_PLUGIN_API const Deki::ComponentMeta* DekiPluginGetComponentMeta(int index)
    {
        return ::DekiCameraGetAutoComponentMeta(index);
    }
#else
    DEKI_PLUGIN_API int DekiPluginGetComponentCount()
    {
        return 0;
    }
    DEKI_PLUGIN_API const Deki::ComponentMeta* DekiPluginGetComponentMeta(int)
    {
        return nullptr;
    }
#endif

    DEKI_PLUGIN_API void DekiPluginRegisterComponents()
    {
#ifdef DEKI_EDITOR
        DekiCameraEnsureRegistered();
#endif
    }

}  // extern "C"
