#include "vl80-brake-latch.h"
#include <cstdlib>
#include <iostream>
int main()
{
    bool latched=false, armed=false;
    int checks=0;
    auto step=[&](bool demand,bool fault,bool emergency,bool zero,bool bp,bool bc,
                  bool expected_latch,bool expected_armed) {
        vl80_brake::updateSubstitutionLatch(demand,fault,emergency,zero,bp,bc,latched,armed);
        ++checks;
        if(latched!=expected_latch || armed!=expected_armed) {
            std::cerr<<"FAIL step "<<checks<<'\n'; std::exit(1);
        }
    };
    step(true,false,false,false,true,true,false,false);
    step(true,true,false,false,true,true,true,false);
    step(true,false,false,false,true,true,true,false);
    step(false,false,false,false,true,true,true,false);
    step(false,false,false,true,true,false,true,true);
    step(false,false,false,true,false,true,true,true);
    step(false,false,false,true,true,true,false,false);
    step(false,false,true,true,true,true,true,false);
    step(false,false,false,true,true,true,false,false);
    step(true,true,false,false,true,true,true,false);
    step(false,false,false,true,true,false,true,true);
    step(true,true,false,false,true,true,true,false);
    std::cout<<"Brake latch PASS: "<<checks<<" checks\n";
}
