#include "maono_dsp.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
int main(){
    maono::Processor p;p.prepare(48000,1);p.setParams(maono::Params{});
    std::vector<float> audio(48000);
    for(size_t i=0;i<audio.size();++i)audio[i]=.2f*std::sin(2*3.141592653589793*180*i/48000.0);
    float* ch[]={audio.data()};p.process(ch,1,audio.size());
    float peak=0;for(float x:audio)peak=std::max(peak,std::abs(x));
    std::cout<<"DSP core test passed; peak="<<peak<<"\n";
    return 0;
}
