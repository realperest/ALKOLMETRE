#pragma once

#include <functional>

namespace wavear {
namespace ui {

class DisplayUi {
public:
    using StartCallback = std::function<void()>;

    bool begin();
    void setStartCallback(StartCallback cb);
    void update(const char* stateText, float promille, float voltage, float tempC, float humidityPct);

private:
    StartCallback onStart_;
    bool ready_;
};

}  // namespace ui
}  // namespace wavear
