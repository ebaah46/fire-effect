#ifndef FIRE_PALETTE_HPP
#define FIRE_PALETTE_HPP

#include <array>
#include <cstdint>

namespace fire {

struct Rgba {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
    std::uint8_t a;
};

namespace palette {

inline const std::array<Rgba, 256> &colors() noexcept {
  static const std::array<Rgba, 256> table = []() {
    std::array<Rgba, 256> t{};

    const int baseColors[7][3] = {{7, 7, 7},      {31, 7, 7},   {87, 23, 7},
                                  {143, 39, 7},   {191, 55, 7}, {215, 103, 15},
                                  {255, 255, 255}};

    for (int i = 0; i < 256; ++i) {
      // Scale i (0-255) across the 6 segments of the base colors
      int scaled = i * 6;
      int colorIndex = scaled / 255;
      int nextColor = std::min(colorIndex + 1, 6);
      float step = static_cast<float>(scaled % 255) / 255.0f;

      int r = static_cast<int>(
          baseColors[colorIndex][0] +
          step * (baseColors[nextColor][0] - baseColors[colorIndex][0]));
      int g = static_cast<int>(
          baseColors[colorIndex][1] +
          step * (baseColors[nextColor][1] - baseColors[colorIndex][1]));
      int b = static_cast<int>(
          baseColors[colorIndex][2] +
          step * (baseColors[nextColor][2] - baseColors[colorIndex][2]));

      t[static_cast<std::size_t>(i)] =
          Rgba{static_cast<std::uint8_t>(r), static_cast<std::uint8_t>(g),
               static_cast<std::uint8_t>(b), 255};
    }
    return t;
  }();
  return table;
}

inline Rgba color(std::uint8_t heat) noexcept { return colors()[heat]; }

} // namespace palette
} // namespace fire

#endif // FIRE_PALETTE_HPP
