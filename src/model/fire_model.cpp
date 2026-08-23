#include "fire_model.hpp"

#include <random>

namespace fire {

FireModel::FireModel(int width, int height) noexcept
    : m_width(width)
    , m_height(height)
    , m_ignitionIntensity(DEFAULT_IGNITION_INTENSITY)
    , m_coolingSpeed(DEFAULT_COOLING_SPEED)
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
    for (int y = h - 2; y >= 0; --y) {
        const int rowBelow = (y + 1) * w;

        for (int x = 0; x < w; ++x) {
            const int left = (x == 0) ? w - 1 : x - 1;
            const int right = (x == w - 1) ? 0 : x + 1;

            // Average 4 cells below: left, center, right of the row below,
            // and center of the row two below (when it exists).
            int heat = static_cast<int>(m_grid[rowBelow + left])
                     + static_cast<int>(m_grid[rowBelow + x])
                     + static_cast<int>(m_grid[rowBelow + right]);
            if (y + 2 < h) {
                heat += static_cast<int>(m_grid[(y + 2) * w + x]);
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

}  // namespace fire