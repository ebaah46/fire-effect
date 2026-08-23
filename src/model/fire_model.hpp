#ifndef FIRE_MODEL_HPP
#define FIRE_MODEL_HPP

namespace fire {

class FireModel {
public:
    explicit FireModel(int width, int height) noexcept;
    ~FireModel() noexcept = default;
    FireModel(const FireModel&) = delete;
    FireModel& operator=(const FireModel&) = delete;
    FireModel(FireModel&&) = default;
    FireModel& operator=(FireModel&&) = default;
};

}  // namespace fire

#endif  // FIRE_MODEL_HPP