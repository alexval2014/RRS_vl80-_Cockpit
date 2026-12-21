#pragma once
class Trigger {
 bool state=false;
public:
 // Interface-only double; native sound encoding is not tested here.
 enum { ON_SOUND = 0, OFF_SOUND = 1 };
 float getSoundSignal(unsigned long long) const { return 0.0f; }
 void set() { state=true; }
 void reset() { state=false; }
 bool getState() const { return state; }
};
