#ifndef _BMP_HPP_INCLUDED_
#define _BMP_HPP_INCLUDED_

#include <fstream>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <array>

namespace inderp
{
namespace bmp
{
struct Pixel
{
    std::uint8_t r { 0 };
    std::uint8_t g { 0 };
    std::uint8_t b { 0 };
};

template<typename Value>
Pixel jetColorMap(const Value& i_value, const Value& i_minValue, const Value& i_maxValue)
{
    const auto value      = std::clamp(i_value, i_minValue, i_maxValue);
    const auto deltaValue = i_maxValue - i_minValue;

    Value r = 1.0;
    Value g = 1.0;
    Value b = 1.0;
    if (value < (i_minValue + 0.25 * deltaValue))
    {
        r = 0;
        g = 4 * (value - i_minValue) / deltaValue;
    }
    else if (value < (i_minValue + 0.5 * deltaValue))
    {
        r = 0;
        b = 1 + 4 * (i_minValue + 0.25 * deltaValue - value) / deltaValue;
    }
    else if (value < (i_minValue + 0.75 * deltaValue))
    {
        r = 4 * (value - i_minValue - 0.5 * deltaValue) / deltaValue;
        b = 0;
    }
    else
    {
        g = 1 + 4 * (i_minValue + 0.75 * deltaValue - value) / deltaValue;
        b = 0;
    }

    return Pixel { static_cast<std::uint8_t>(255 * r), static_cast<std::uint8_t>(255 * g),
                   static_cast<std::uint8_t>(255 * b) };
}

template<typename Value>
Pixel greyscaleColorMap(const Value& i_value, const Value& i_valueMin, const Value& i_valueMax)
{
    const auto value = std::clamp(i_value, i_valueMin, i_valueMax) / (i_valueMax - i_valueMin);

    auto toChannel = [](const Value& v)
    {
        // assert(0 <= v && v <= 1.0);
        return static_cast<std::uint8_t>(255 * std::clamp(v, 0.0, 1.0));
    };

    return Pixel { toChannel(value), toChannel(value), toChannel(value) };
}

template<typename Value>
std::vector<Pixel> convertToRGBImage(const Value* const i_values, const int i_sizeX, const int i_sizeY)
{
    const auto size                 = i_sizeX * i_sizeY;
    const auto [valueMin, valueMax] = std::minmax_element(i_values, i_values + size);

    std::vector<Pixel> pixels(size);
    int                valueIdx = 0;
    for (int i = 0; i < i_sizeX; i++)
    {
        for (int j = 0; j < i_sizeY; j++)
        {
            pixels[valueIdx] = greyscaleColorMap<Value>(i_values[valueIdx], *valueMin, *valueMax);
            valueIdx++;
        }
    }
    return pixels;
}


void writeBitmapImage(const Pixel* const image, const int height, const int width, const std::string& imageFileName)
{
    constexpr int pixelSize      = sizeof(Pixel);
    constexpr int fileHeaderSize = 14;
    constexpr int infoHeaderSize = 40;

    const int widthInBytes = width * pixelSize;

    const std::array<char, 3> padding     = { 0, 0, 0 };
    const int                 paddingSize = (4 - (widthInBytes) % 4) % 4;
    const int                 stride      = widthInBytes + paddingSize;
    const int                 fileSize    = fileHeaderSize + infoHeaderSize + stride * height;

    FILE* const imageFile = fopen(imageFileName.c_str(), "wb");

    const std::array<char, fileHeaderSize> fileHeader = {
        'B',
        'M',
        (char)(fileSize),
        (char)(fileSize >> 8),
        (char)(fileSize >> 16),
        (char)(fileSize >> 24),
        0,
        0,
        0,
        0,
        (char)(fileHeaderSize + infoHeaderSize),
        0,
        0,
        0,
    };
    fwrite(fileHeader.data(), 1, fileHeaderSize, imageFile);

    const std::array<char, infoHeaderSize> infoHeader = {
        (char)(infoHeaderSize),
        0,
        0,
        0,
        (char)(width),
        (char)(width >> 8),
        (char)(width >> 16),
        (char)(width >> 24),
        (char)(height),
        (char)(height >> 8),
        (char)(height >> 16),
        (char)(height >> 24),
        (char)(1),
        0,
        (char)(pixelSize * 8),
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
    };
    fwrite(infoHeader.data(), 1, infoHeaderSize, imageFile);

    for (int i = 0; i < height; ++i)
    {
        fwrite(image + i * width, pixelSize, width, imageFile);
        fwrite(padding.data(), 1, paddingSize, imageFile);
    }

    fclose(imageFile);
}


template<typename Value>
void writeBitmapImage(const Value* const i_values, const int i_sizeX, const int i_sizeY,
                      const std::string& i_imageFileName)
{
    const auto image = convertToRGBImage(i_values, i_sizeX, i_sizeY);
    writeBitmapImage(image.data(), i_sizeX, i_sizeY, i_imageFileName);
}

}  // namespace bmp
}  // namespace inderp

#endif
