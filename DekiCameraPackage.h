#pragma once

#ifdef _WIN32
#ifdef DEKI_CAMERA_EXPORTS
#define DEKI_CAMERA_API __declspec(dllexport)
#else
#define DEKI_CAMERA_API __declspec(dllimport)
#endif
#else
#define DEKI_CAMERA_API __attribute__((visibility("default")))
#endif
