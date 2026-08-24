#ifndef FIRE_MODEL_HPP
#define FIRE_MODEL_HPP

#include <cstdint>
#include <vector>

namespace fire {

// FireModel — the classic demoscene fire simulation.
//
// Each cell in the grid holds a heat value from 0 (cold) to 255 (MAX_HEAT).
// The simulation runs in-place, bottom to top, one row at a time.
//
// Algorithm per call to update():
//
//   1. Ignite — randomly set cells on the bottom row to MAX_HEAT.
//      ignitionIntensity controls how many cells catch fire each frame.
//
//   2. Spread — for every pixel above the bottom, compute its new heat as
//      the average of the three cells below it (left, center, right) plus
//      the cell two rows below.  This averages to a rising column of heat
//      that decays the further it travels from the source.
//
//      Wind shifts the sampling window horizontally: wind=+1 shifts the
//      center left, so heat drifts rightward as it rises.
//
//   3. Cool — subtract a random amount of heat (0 to coolingSpeed * 3)
//      from each cell, then clamp to [0, 255].
//
// The bottom-to-top order is intentional: each pixel depends only on pixels
// below it, which have already been updated for this frame.

class FireModel {
public:
  static constexpr int MAX_HEAT = 255;
  static constexpr float DEFAULT_IGNITION_INTENSITY = 0.85f;
  static constexpr int DEFAULT_COOLING_SPEED = 3;
  static constexpr float DEFAULT_WIND = 0.0f;

    explicit FireModel(int width, int height) noexcept;
    ~FireModel() noexcept = default;
    FireModel(const FireModel&) = delete;
    FireModel& operator=(const FireModel&) = delete;
    FireModel(FireModel&&) = default;
    FireModel& operator=(FireModel&&) = default;

    void update() noexcept;
    void clear() noexcept;

    [[nodiscard]] const std::uint8_t* data() const noexcept { return m_grid.data(); }
    [[nodiscard]] int width() const noexcept { return m_width; }
    [[nodiscard]] int height() const noexcept { return m_height; }

    void setIgnitionIntensity(float intensity) noexcept;
    [[nodiscard]] float ignitionIntensity() const noexcept { return m_ignitionIntensity; }

  void setCoolingSpeed(int speed) noexcept;
  [[nodiscard]] int coolingSpeed() const noexcept { return m_coolingSpeed; }

  void setWind(float wind) noexcept;
  [[nodiscard]] float wind() const noexcept { return m_wind; }

private:
    [[nodiscard]] inline std::uint8_t randomByte() noexcept
    {
        m_rngState ^= m_rngState << 13;
        m_rngState ^= m_rngState >> 7;
        m_rngState ^= m_rngState << 17;
        return static_cast<std::uint8_t>(m_rngState >> 56);
    }

  int m_width;
  int m_height;
  float m_ignitionIntensity;
  int m_coolingSpeed;
  float m_wind;
  std::vector<std::uint8_t> m_grid;
  std::uint64_t m_rngState;
};

}  // namespace fire

#endif  // FIRE_MODEL_HPP