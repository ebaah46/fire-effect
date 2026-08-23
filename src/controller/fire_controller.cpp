#include "fire_controller.hpp"

#include <QSGSimpleTextureNode>
#include <QtGui/QColor>

#include "fire_palette.hpp"

FireController::FireController(QQuickItem *parent)
    : QQuickItem(parent), m_model(DEFAULT_GRID_WIDTH, DEFAULT_GRID_HEIGHT),
      m_image(DEFAULT_GRID_WIDTH, DEFAULT_GRID_HEIGHT,
              QImage::Format_ARGB32_Premultiplied),
      m_gridWidth(DEFAULT_GRID_WIDTH), m_gridHeight(DEFAULT_GRID_HEIGHT) {
  setFlag(ItemHasContents, true);
  m_frameTimer.start();
}

void FireController::allocateModel() {
  m_model = fire::FireModel(m_gridWidth, m_gridHeight);
}

void FireController::allocateImage() {
  m_image =
      QImage(m_gridWidth, m_gridHeight, QImage::Format_ARGB32_Premultiplied);
}

void FireController::setGridWidth(int w) {
  if (m_gridWidth == w || w < 1)
    return;

  m_gridWidth = w;
  allocateModel();
  allocateImage();
  emit gridWidthChanged();
}

void FireController::setGridHeight(int h) {
  if (m_gridHeight == h || h < 1)
    return;

  m_gridHeight = h;
  allocateModel();
  allocateImage();
  emit gridHeightChanged();
}

void FireController::setIntensity(float intensity) {
  m_model.setIgnitionIntensity(intensity);
  emit intensityChanged();
}

void FireController::setCoolingSpeed(int speed) {
  m_model.setCoolingSpeed(speed);
  emit coolingSpeedChanged();
}

void FireController::setWind(float wind) {
  m_model.setWind(wind);
  emit windChanged();
}

void FireController::itemChange(ItemChange change,
                                const ItemChangeData &value) {
  if (change == ItemSceneChange) {
    if (m_frameConnection) {
      disconnect(m_frameConnection);
      m_frameConnection = {};
    }

    QQuickWindow *const win = value.window;
    if (win) {
      m_frameConnection = connect(win, &QQuickWindow::afterAnimating, this,
                                  &FireController::tick);
    }
  }

  QQuickItem::itemChange(change, value);
}

void FireController::tick() {
  m_model.update();

  const int numPixels = m_gridWidth * m_gridHeight;
  auto *pixels = reinterpret_cast<QRgb *>(m_image.bits());
  const auto *heat = m_model.data();
  const auto &pal = fire::palette::colors();

  const float amp = m_model.ignitionIntensity();
  for (int i = 0; i < numPixels; ++i) {
    const int idx = static_cast<int>(static_cast<float>(heat[i]) * amp);
    pixels[i] = qRgba(pal[idx].r, pal[idx].g, pal[idx].b, std::uint8_t{255});
  }

  // Use fixed time window averaging method to calculate FPS
  ++m_frameCount;
  const qint64 elapsed = m_frameTimer.elapsed();
  if (elapsed >= 500) {
    const int newFps = static_cast<int>(m_frameCount * 1000LL / elapsed);
    if (newFps != m_fps) {
      m_fps = newFps;
      emit fpsChanged();
    }
    m_frameCount = 0;
    m_frameTimer.restart();
  }

  update();
}

QSGNode *FireController::updatePaintNode(QSGNode *oldNode,
                                         UpdatePaintNodeData *) {
  QQuickWindow *const win = window();
  if (!win || m_image.isNull()) {
    delete oldNode;
    return nullptr;
  }

  auto *node = static_cast<QSGSimpleTextureNode *>(oldNode);
  if (!node) {
    node = new QSGSimpleTextureNode();
    node->setFiltering(QSGTexture::Nearest); // Crisp pixel art scaling
  }

  QSGTexture *oldTexture = node->texture();
  QSGTexture *newTexture = win->createTextureFromImage(m_image);
  node->setTexture(newTexture);
  node->setRect(boundingRect());
  delete oldTexture;
  return node;
}

void FireController::releaseResources() noexcept {
  if (m_frameConnection) {
    disconnect(m_frameConnection);
    m_frameConnection = {};
  }
  m_image = {};
  QQuickItem::releaseResources();
}
