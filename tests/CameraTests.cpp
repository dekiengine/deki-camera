#include <gtest/gtest.h>

#include <Camera.h>

#include <array>
#include <cstdint>

using namespace DekiCamera;

TEST(Camera, NoneUntilADriverIsSet)
{
    EXPECT_EQ(Camera::GetCurrent(), nullptr);
}

TEST(Camera, GreyIsTheGreenOfEachPixel)
{
    constexpr std::array<uint16_t, 5> kPixels{ 0x0000, 0xFFFF, 0x07E0, 0xF81F, 0x0400 };
    std::array<uint8_t, 5> grey{};
    ToGrey(kPixels, grey);
    EXPECT_EQ(grey, (std::array<uint8_t, 5>{ 0, 255, 255, 0, 130 }));
}

TEST(Camera, GreyStopsAtTheShorter)
{
    constexpr std::array<uint16_t, 3> kPixels{ 0xFFFF, 0xFFFF, 0xFFFF };
    std::array<uint8_t, 2> grey{};
    ToGrey(kPixels, grey);
    EXPECT_EQ(grey, (std::array<uint8_t, 2>{ 255, 255 }));
}
