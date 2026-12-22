#pragma once
#include <array>
#include <cstddef>

namespace maono {
struct Params {
    std::array<float,10> gainDb{-1.0f,0.5f,-1.5f,-1.0f,0.0f,1.0f,1.8f,1.0f,0.5f,0.0f};
    float highPassHz=75.0f;
    bool highPassOn=true;
    bool gateOn=true;
    float gateThresholdDb=-48.0f;
    float gateFloorDb=-65.0f;
    bool compressorOn=true;
    float compressorThresholdDb=-20.0f;
    float compressorRatio=2.2f;
    float compressorAttackMs=8.0f;
    float compressorReleaseMs=110.0f;
    float makeupDb=1.0f;
    bool limiterOn=true;
    float limiterCeilingDb=-1.0f;
    float outputDb=0.0f;
};

class Processor {
public:
    void prepare(double sampleRate, int channels);
    void setParams(const Params& p);
    void process(float* const* channels, int channelCount, std::size_t frames);
    void reset();
private:
    struct Biquad {
        float b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
        float run(float x);
        void peak(double sr,float freq,float gainDb,float q);
        void highpass(double sr,float freq,float q);
    };
    static constexpr std::array<float,10> freqs{60,120,250,500,1000,2000,4000,8000,12000,16000};
    double sr_=48000.0;
    int channels_=1;
    Params params_{};
    std::array<std::array<Biquad,11>,2> filters_{};
    std::array<float,2> env_{0,0}, gateGain_{1,1};
    float makeup_=1, output_=1, ceiling_=0.8912509f;
    void updateFilters();
};
}
