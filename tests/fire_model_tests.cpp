#include <gtest/gtest.h>

#include "fire_model.hpp"

#include <algorithm>

// =============================================================================
// 1. Heat source originates from the bottom
// =============================================================================

TEST(FireModelTest, bottomRowIgnitedAfterUpdate)
{
    fire::FireModel model(160, 120);
    model.setIgnitionIntensity(1.0f);
    model.update();

    const auto* ptr = model.data();
    const auto* bottomRow =
        ptr + static_cast<std::size_t>((model.height() - 1) * model.width());

    bool anyHighHeat = std::any_of(bottomRow, bottomRow + model.width(),
                                   [](auto v) { return v > 0; });
    EXPECT_TRUE(anyHighHeat);
}

// =============================================================================
// 2. Clearing the grid resets all heat to zero
// =============================================================================

TEST(FireModelTest, clearResetsAllHeatToZero)
{
    fire::FireModel model(160, 120);
    model.setIgnitionIntensity(1.0f);
    model.update();
    model.clear();

    const std::size_t total =
        static_cast<std::size_t>(model.width()) * static_cast<std::size_t>(model.height());
    const auto* ptr = model.data();
    EXPECT_TRUE(std::all_of(ptr, ptr + total, [](auto v) { return v == 0; }));
}

// =============================================================================
// 3. Upward propagation of heat
// =============================================================================

TEST(FireModelTest, heatPropagatesUpward) {
  fire::FireModel model(80, 60);
  model.setIgnitionIntensity(0.8f);

  for (int i = 0; i < 150; ++i) {
    model.update();
  }

  const auto *ptr = model.data();
  const auto *midRow =
      ptr + static_cast<std::size_t>((model.height() / 2) * model.width());
  bool hasHeat =
      std::any_of(midRow, midRow + model.width(), [](auto v) { return v > 0; });
  EXPECT_TRUE(hasHeat);
}

// =============================================================================
// 4. Wind interfaces correctly
// =============================================================================

TEST(FireModelTest, windDoesNotCauseOutOfBoundsValues) {
  // Smoke test: run both wind directions and verify all values stay in range.
  for (float w : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) {
    fire::FireModel model(40, 30);
    model.setIgnitionIntensity(0.5f);
    model.setWind(w);
    for (int i = 0; i < 100; ++i) {
      model.update();
    }
    const auto *ptr = model.data();
    const std::size_t total = static_cast<std::size_t>(model.width()) *
                              static_cast<std::size_t>(model.height());
    for (std::size_t j = 0; j < total; ++j) {
      EXPECT_LE(ptr[j], fire::FireModel::MAX_HEAT);
    }
  }
}
