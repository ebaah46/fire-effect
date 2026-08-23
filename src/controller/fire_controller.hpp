#ifndef FIRE_CONTROLLER_HPP
#define FIRE_CONTROLLER_HPP

#include <QtQuick/QQuickItem>

class FireController : public QQuickItem {
    Q_OBJECT
    QML_ELEMENT

public:
    explicit FireController(QQuickItem* parent = nullptr);
    ~FireController() noexcept override = default;

    FireController(const FireController&) = delete;
    FireController& operator=(const FireController&) = delete;
};

#endif  // FIRE_CONTROLLER_HPP
