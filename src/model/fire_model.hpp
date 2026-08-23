#ifndef FIRE_MODEL_HPP
#define FIRE_MODEL_HPP

#include <cstdint>
#include <vector>

namespace fire {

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