#ifndef FIRE_CONTROLLER_HPP
#define FIRE_CONTROLLER_HPP

#include <QElapsedTimer>
#include <QImage>
#include <QtQuick/QQuickItem>

#include "fire_model.hpp"

// ---------------------------------------------------------------------------
// FireController — bridges the fire simulation to the Qt Quick scene graph.
//
// The class owns a pure-C++ FireModel and drives one simulation step per
// frame by connecting to QQuickWindow::afterAnimating. After each step it
// maps the model's heat grid through a fire palette into a pre-allocated
// QImage (Format_ARGB32_Premultiplied), then calls update() to schedule a
// scene graph repaint.
//
// Painting is done in updatePaintNode() via a QSGSimpleTextureNode.  Each
// frame the current QImage is uploaded to GPU memory through
// createTextureFromImage() — no intermediate copies, direct from CPU image
// to GPU texture.
//
// Exposed QML properties:
//   gridWidth/Height   — simulation grid size (reallocates model + image)
//   intensity          — ignition intensity (0–1) and visual brightness
//   coolingSpeed       — per-frame heat decay (0–5)
//   wind               — horizontal heat drift (-5–5)
//   fps                — measured frame rate, updated twice per second
// ---------------------------------------------------------------------------
class FireController : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(
      int gridWidth READ gridWidth WRITE setGridWidth NOTIFY gridWidthChanged)
  Q_PROPERTY(int gridHeight READ gridHeight WRITE setGridHeight NOTIFY
                 gridHeightChanged)
  Q_PROPERTY(
      float intensity READ intensity WRITE setIntensity NOTIFY intensityChanged)
  Q_PROPERTY(int coolingSpeed READ coolingSpeed WRITE setCoolingSpeed NOTIFY
                 coolingSpeedChanged)
  Q_PROPERTY(float wind READ wind WRITE setWind NOTIFY windChanged)
  Q_PROPERTY(int fps READ fps NOTIFY fpsChanged)

public:
  explicit FireController(QQuickItem *parent = nullptr);
  ~FireController() noexcept override = default;

  FireController(const FireController &) = delete;
  FireController &operator=(const FireController &) = delete;

  [[nodiscard]] int gridWidth() const noexcept { return m_gridWidth; }
  [[nodiscard]] int gridHeight() const noexcept { return m_gridHeight; }
  [[nodiscard]] float intensity() const noexcept {
    return m_model.ignitionIntensity();
  }
  [[nodiscard]] int coolingSpeed() const noexcept {
    return m_model.coolingSpeed();
  }
  [[nodiscard]] float wind() const noexcept { return m_model.wind(); }
  [[nodiscard]] int fps() const noexcept { return m_fps; }

public slots:
  void setGridWidth(int w);
  void setGridHeight(int h);
  void setIntensity(float intensity);
  void setCoolingSpeed(int speed);
  void setWind(float wind);

signals:
  void gridWidthChanged();
  void gridHeightChanged();
  void intensityChanged();
  void coolingSpeedChanged();
  void windChanged();
  void fpsChanged();

protected:
  void itemChange(ItemChange change, const ItemChangeData &value) override;
  QSGNode *updatePaintNode(QSGNode *oldNode,
                           UpdatePaintNodeData *data) override;
  void releaseResources() noexcept override;

private:
  void allocateModel();
  void allocateImage();
  void tick();

  fire::FireModel m_model;
  QImage m_image;

  static constexpr int DEFAULT_GRID_WIDTH = 160;
  static constexpr int DEFAULT_GRID_HEIGHT = 120;

  int m_gridWidth{DEFAULT_GRID_WIDTH};
  int m_gridHeight{DEFAULT_GRID_HEIGHT};
  int m_fps = 0;
  int m_frameCount = 0;
  QElapsedTimer m_frameTimer;
  QMetaObject::Connection m_frameConnection;
};

#endif // FIRE_CONTROLLER_HPP
