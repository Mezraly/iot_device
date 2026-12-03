#include <alarm_logic/alarm_logic.hpp>

namespace alarm_logic {
Status evaluate(float temperatureC, float lowC, float highC) {
    // TODO: Return Low when temperature <= low threshold.
    // TODO: Return High when temperature >= high threshold.
    // TODO: Return Normal otherwise.
    return Status::Normal; // temporary placeholder: replace this implementation
}

const char* to_string(Status status) {
    // TODO: Map each Status value to a printable status label.
    return "TODO"; // temporary placeholder: replace this implementation
}
} // namespace alarm_logic
