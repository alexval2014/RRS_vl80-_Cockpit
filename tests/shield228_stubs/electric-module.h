#pragma once
#include <array>
#include <vector>
#include <cstddef>
using std::size_t;
struct QObject {};
#define Q_NULLPTR nullptr
struct QDomNode { bool isNull() const { return true; } };
struct CfgReader {
 QDomNode getFirstSection(const char*) { return {}; }
 QDomNode getNextSection() { return {}; }
 void getInt(QDomNode,const char*,int&) {}
 void getBool(QDomNode,const char*,bool&) {}
};
using state_vector_t = std::vector<double>;
enum { KEY_Space, KEY_B, KEY_Delete };
class ElectricModule {
protected:
 std::vector<double> input_wire, output_wire;
 virtual void preStep(state_vector_t&,double) {}
 virtual void ode_system(const state_vector_t&,state_vector_t&,double) {}
 virtual void load_config(CfgReader&) {}
 virtual void stepKeysControl(double,double) {}
 bool getKeyState(int) const { return false; }
public:
 ElectricModule(size_t i,size_t o,QObject*) : input_wire(i),output_wire(o) {}
 virtual ~ElectricModule() = default;
 void setInputVoltage(size_t i,double u) { input_wire.at(i)=u; }
 double getOutputVoltage(size_t i) const { return output_wire.at(i); }
 void step(double t,double dt) { state_vector_t y; stepKeysControl(t,dt); preStep(y,t); }
};
