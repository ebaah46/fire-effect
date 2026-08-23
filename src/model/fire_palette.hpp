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

inline const std::array<Rgba, 256>& colors() noexcept
{
    static const std::array<Rgba, 256> table = []() {
        std::array<Rgba, 256> t{};
        for (int i = 0; i < 256; ++i) {
            std::uint8_t r = 0, g = 0, b = 0;

            if (i < 64) {
                // Black → dark red
                r = static_cast<std::uint8_t>(i * 2);
            } else if (i < 128) {
                // Red → orange
                r = 255;
                g = static_cast<std::uint8_t>((i - 64) * 2);
            } else if (i < 192) {
                // Orange → yellow
                r = 255;
                g = 127 + static_cast<std::uint8_t>((i - 128) / 2);
            } else {
                // Yellow → white
                r = 255;
                g = 255;
                b = static_cast<std::uint8_t>((i - 192) * 3);
            }

            t[static_cast<std::size_t>(i)] = Rgba{r, g, b, 255};
        }
        return t;
    }();
    return table;
}

inline Rgba color(std::uint8_t heat) noexcept
{
    return colors()[heat];
}

}  // namespace palette
}  // namespace fire

#endif  // FIRE_PALETTE_HPP