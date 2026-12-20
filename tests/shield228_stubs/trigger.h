#pragma once
class Trigger {
 bool state=false;
public:
 void set() { state=true; }
 void reset() { state=false; }
 bool getState() const { return state; }
};
