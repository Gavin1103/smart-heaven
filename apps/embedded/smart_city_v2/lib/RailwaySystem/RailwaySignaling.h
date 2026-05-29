#ifndef RAILWAY_SIGNALING_H
#define RAILWAY_SIGNALING_H

#include <Arduino.h>
#include "city_config.h"

namespace railway {

/// Drives the four crossing LEDs over direct ESP32 GPIO: a red and a green
/// facing each road side. Both sides always mirror each other, so the public
/// API exposes one logical state and writes the matching pair of pins.
///
///   setIdle()        — greens on, reds off   (safe to cross, barriers up)
///   setWarning(on)   — reds on/off, greens off (flashing approach warning)
///   setStop()        — reds on, greens off    (barriers down, train passing)
///   allOff()         — everything off         (lamp test / shutdown)
///
/// LEDs are active-HIGH. Outputs are only written when a value changes, so
/// update() is a no-op — the caller toggles the flash phase via setWarning().
class RailwaySignaling {
public:
    bool begin();
    void update();

    void setIdle();
    void setWarning(bool flashOn);
    void setStop();
    void allOff();

    // Inspectors (used by hwtest / unit tests)
    bool redOn()   const { return _red; }
    bool greenOn() const { return _green; }

private:
    bool _red   = false;
    bool _green = false;

    void _apply();
};

} // namespace railway

#endif // RAILWAY_SIGNALING_H
