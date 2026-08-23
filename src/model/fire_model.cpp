#include "fire_model.hpp"

#include <algorithm>
#include <random>

namespace fire {

FireModel::FireModel(int width, int height) noexcept
    : m_width(width)
    , m_height(height)
    , m_ignitionIntensity(DEFAULT_IGNITION_INTENSITY)
    , m_coolingSpeed(DEFAULT_COOLING_SPEED)
    , m_wind(DEFAULT_WIND)
    , m_grid(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), 0)
    , m_rngState(std::random_device{}())
{
}

void FireModel::update() noexcept
{
    const int w = m_width;
    const int h = m_height;

    // 1. Ignite bottom row — randomly set cells to MAX_HEAT
    const std::uint8_t ignitionThreshold = static_cast<std::uint8_t>(
        m_ignitionIntensity * 255.0f);
    for (int x = 0; x < w; ++x) {
        if (randomByte() < ignitionThreshold) {
            m_grid[(h - 1) * w + x] = MAX_HEAT;
        }
    }

    // 2. Spread heat upward and cool, bottom row → top
    //    Wind shifts the horizontal sampling kernel opposite to the wind
    //    direction: when wind > 0 (right), we sample from cells further LEFT
    //    on the row below, so heat drifts rightward as it rises.
    const int windShift = static_cast<int>(std::round(m_wind));

    for (int y = h - 2; y >= 0; --y) {
        const int rowBelow = (y + 1) * w;

        for (int x = 0; x < w; ++x) {
            // Negate windShift so sampling shifts opposite to wind direction.
            // wind=+1 (right): center shifts left → heat drifts right ✓
            // wind=-1 (left):  center shifts right → heat drifts left ✓
            const int cx = x - windShift;
            const int lx = cx - 1;
            const int rx = cx + 1;

            const auto wrap = [w](int v) noexcept -> int {
                v %= w;
                return v < 0 ? v + w : v;
            };

            // Average 4 cells below: left, center, right of the row below,
            // and center of the row two below (when it exists).
            int heat = static_cast<int>(m_grid[rowBelow + wrap(lx)])
                     + static_cast<int>(m_grid[rowBelow + wrap(cx)])
                     + static_cast<int>(m_grid[rowBelow + wrap(rx)]);
            if (y + 2 < h) {
                heat += static_cast<int>(m_grid[(y + 2) * w + wrap(cx)]);
                heat /= 4;
            } else {
                heat /= 3;
            }

            // Subtract random cooling
            if (m_coolingSpeed > 0) {
                const int cooling = static_cast<int>(randomByte() & 3) * m_coolingSpeed;
                heat -= cooling;
            }

            m_grid[y * w + x] = static_cast<std::uint8_t>(
                std::clamp(heat, 0, MAX_HEAT));
        }
    }
}

void FireModel::clear() noexcept
{
    std::fill(m_grid.begin(), m_grid.end(), std::uint8_t{0});
}

void FireModel::setIgnitionIntensity(float intensity) noexcept
{
    m_ignitionIntensity = intensity;
}

void FireModel::setCoolingSpeed(int speed) noexcept
{
    m_coolingSpeed = speed;
}

void FireModel::setWind(float wind) noexcept
{
    m_wind = wind;
}

}  // namespace fire