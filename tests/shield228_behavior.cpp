// Compile actual Shield_228 source against isolated dependency doubles.
// This is not a real SDK Device scheduler or a locomotive runtime test.
#include <shield-228.h>
#include <iostream>
#include <cstdlib>
int main() {
 Shield_228 s(Shield_228::INPUTS_NUM,Shield_228::OUTPUTS_NUM);
 s.setExternalControl(true);
 const size_t buttons[]={Shield_228::TUMBLER_SVISTOK,Shield_228::TUMBLER_TIFON,Shield_228::TUMBLER_SAND};
 const size_t wires[]={Shield_228::N178,Shield_228::E57,Shield_228::E36};
 auto check=[&](unsigned mask,double voltage) {
  s.setInputVoltage(Shield_228::N014,voltage);
  s.step(0,0.01);
  for(unsigned i=0;i<3;++i) {
   if(s.getOutputVoltage(wires[i]) != ((mask&(1u<<i))?voltage:0.0)) {
    std::cerr<<"contact mismatch mask="<<mask<<" wire="<<i<<" supply="<<voltage<<"\n";
    std::exit(1);
   }
  }
 };
 check(0,50);
 for(unsigned mask=0;mask<8;++mask) {
  for(unsigned i=0;i<3;++i) s.setButtonState(buttons[i],(mask&(1u<<i))!=0);
  check(mask,50); check(mask,50); check(mask,0); check(mask,50);
  s.setButtonState(999,true); check(mask,50);
  for(auto i:buttons) s.setButtonState(i,false);
  check(0,50);
 }
 s.setButtonState(buttons[0],true);
 s.setExternalControl(false);
 check(0,50); // legacy double has no pressed keys
 std::cout<<"Shield_228 isolated contact test PASS\n";
}
