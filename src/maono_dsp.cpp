#include "maono_dsp.h"
#include <algorithm>
#include <cmath>

namespace maono {
namespace {
constexpr float pi=3.14159265358979323846f;
float db(float v){return std::pow(10.0f,v/20.0f);}
float clampv(float v,float lo,float hi){return std::max(lo,std::min(hi,v));}
}
float Processor::Biquad::run(float x){
    const float y=b0*x+z1;
    z1=b1*x-a1*y+z2; z2=b2*x-a2*y; return y;
}
void Processor::Biquad::peak(double sr,float f,float gain,float q){
    const float A=std::pow(10.0f,gain/40.0f);
    const float w=2*pi*clampv(f,10.0f,float(sr*.45))/float(sr);
    const float c=std::cos(w),s=std::sin(w),alpha=s/(2*std::max(.1f,q));
    const float a0=1+alpha/A;
    b0=(1+alpha*A)/a0; b1=(-2*c)/a0; b2=(1-alpha*A)/a0;
    a1=(-2*c)/a0; a2=(1-alpha/A)/a0;
}
void Processor::Biquad::highpass(double sr,float f,float q){
    const float w=2*pi*clampv(f,10.0f,float(sr*.4))/float(sr);
    const float c=std::cos(w),s=std::sin(w),alpha=s/(2*q),a0=1+alpha;
    b0=((1+c)*.5f)/a0; b1=(-(1+c))/a0; b2=((1+c)*.5f)/a0;
    a1=(-2*c)/a0; a2=(1-alpha)/a0;
}
void Processor::prepare(double sr,int ch){sr_=std::max(8000.0,sr);channels_=std::clamp(ch,1,2);reset();updateFilters();}
void Processor::reset(){
    for(auto& c:filters_)for(auto& f:c){f.z1=0;f.z2=0;}
    env_={0,0};gateGain_={1,1};
}
void Processor::setParams(const Params& p){
    params_=p;
    params_.compressorRatio=clampv(p.compressorRatio,1,10);
    params_.gateThresholdDb=clampv(p.gateThresholdDb,-80,-10);
    params_.highPassHz=clampv(p.highPassHz,25,250);
    params_.makeupDb=clampv(p.makeupDb,-6,12);
    params_.outputDb=clampv(p.outputDb,-18,12);
    makeup_=db(params_.makeupDb);output_=db(params_.outputDb);
    ceiling_=db(clampv(params_.limiterCeilingDb,-12,0));
    updateFilters();
}
void Processor::updateFilters(){
    for(int ch=0;ch<2;++ch){
        if(params_.highPassOn)filters_[ch][0].highpass(sr_,params_.highPassHz,.7071f);
        else filters_[ch][0].peak(sr_,100,0,.7071f);
        for(size_t i=0;i<freqs.size();++i)filters_[ch][i+1].peak(sr_,freqs[i],params_.gainDb[i],1.0f);
    }
}
void Processor::process(float* const* data,int count,size_t frames){
    if(!data||count<1)return;
    const int n=std::min(count,channels_);
    const float gateOpen=db(params_.gateThresholdDb),gateFloor=db(params_.gateFloorDb);
    const float threshold=db(params_.compressorThresholdDb);
    const float atk=std::exp(-1.0f/(float(sr_)*std::max(.001f,params_.compressorAttackMs)*.001f));
    const float rel=std::exp(-1.0f/(float(sr_)*std::max(.001f,params_.compressorReleaseMs)*.001f));
    const float gAtk=std::exp(-1.0f/(float(sr_)*.004f)),gRel=std::exp(-1.0f/(float(sr_)*.08f));
    for(size_t i=0;i<frames;++i)for(int ch=0;ch<n;++ch){
        float x=data[ch][i];x=filters_[ch][0].run(x);
        for(int b=1;b<11;++b)x=filters_[ch][b].run(x);
        const float a=std::abs(x),coef=a>env_[ch]?atk:rel;
        env_[ch]=coef*env_[ch]+(1-coef)*a;
        if(params_.gateOn){
            const float target=env_[ch]>=gateOpen?1.0f:gateFloor;
            const float gc=target>gateGain_[ch]?gAtk:gRel;
            gateGain_[ch]=gc*gateGain_[ch]+(1-gc)*target;x*=gateGain_[ch];
        }
        if(params_.compressorOn&&env_[ch]>threshold&&env_[ch]>1e-7f){
            const float over=20*std::log10(env_[ch]/threshold);
            const float reduction=over*(1-1/params_.compressorRatio);
            x*=db(-reduction);
        }
        x*=makeup_*output_;
        if(params_.limiterOn)x=clampv(x,-ceiling_,ceiling_);
        data[ch][i]=x;
    }
}
}
