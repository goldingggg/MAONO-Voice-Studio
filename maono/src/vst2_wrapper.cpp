#include "vst2_minimal.h"
#include "maono_dsp.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>

namespace {
constexpr int kParams = 18;
struct Instance {
    AEffect effect{};
    maono::Processor processor;
    maono::Params params{};
    double sampleRate = 48000.0;
    int blockSize = 512;
    audioMasterCallback host = nullptr;
};

void apply(Instance* self) { self->processor.setParams(self->params); }
void setParameter(AEffect* effect, VstInt32 index, float value) {
    auto* s = static_cast<Instance*>(effect->object);
    if (!s || index < 0 || index >= kParams) return;
    value = std::clamp(value, 0.0f, 1.0f);
    if (index < 10) s->params.gainDb[static_cast<size_t>(index)] = value * 24.0f - 12.0f;
    else switch (index) {
        case 10: s->params.highPassOn = value >= .5f; break;
        case 11: s->params.highPassHz = 25.0f + value * 225.0f; break;
        case 12: s->params.gateOn = value >= .5f; break;
        case 13: s->params.gateThresholdDb = -80.0f + value * 70.0f; break;
        case 14: s->params.compressorOn = value >= .5f; break;
        case 15: s->params.compressorThresholdDb = -40.0f + value * 35.0f; break;
        case 16: s->params.limiterOn = value >= .5f; break;
        case 17: s->params.outputDb = -18.0f + value * 30.0f; break;
    }
    apply(s);
}
float getParameter(AEffect* effect, VstInt32 index) {
    auto* s = static_cast<Instance*>(effect->object);
    if (!s || index < 0 || index >= kParams) return 0.0f;
    if (index < 10) return (s->params.gainDb[static_cast<size_t>(index)] + 12.0f) / 24.0f;
    switch (index) {
        case 10: return s->params.highPassOn ? 1.0f : 0.0f;
        case 11: return (s->params.highPassHz - 25.0f) / 225.0f;
        case 12: return s->params.gateOn ? 1.0f : 0.0f;
        case 13: return (s->params.gateThresholdDb + 80.0f) / 70.0f;
        case 14: return s->params.compressorOn ? 1.0f : 0.0f;
        case 15: return (s->params.compressorThresholdDb + 40.0f) / 35.0f;
        case 16: return s->params.limiterOn ? 1.0f : 0.0f;
        case 17: return (s->params.outputDb + 18.0f) / 30.0f;
    }
    return 0.0f;
}
void processReplacing(AEffect* effect, float** inputs, float** outputs, VstInt32 frames) {
    auto* s = static_cast<Instance*>(effect->object);
    if (!s || !inputs || !outputs || frames <= 0) return;
    float* channels[2] = { inputs[0], inputs[1] ? inputs[1] : inputs[0] };
    s->processor.process(channels, effect->numInputs, static_cast<size_t>(frames));
    for (int ch = 0; ch < effect->numOutputs; ++ch)
        if (outputs[ch] != channels[ch]) std::copy_n(channels[ch], frames, outputs[ch]);
}
VstIntPtr dispatcher(AEffect* effect, VstInt32 opcode, VstInt32, VstIntPtr value, void* ptr, float opt) {
    auto* s = static_cast<Instance*>(effect->object);
    switch (opcode) {
        case effOpen: return 1;
        case effClose: delete s; return 1;
        case effSetSampleRate:
            if (s) { s->sampleRate = opt > 0 ? opt : 48000.0; s->processor.prepare(s->sampleRate, 2); apply(s); }
            return 1;
        case effSetBlockSize: if (s) s->blockSize = static_cast<int>(value); return 1;
        case effMainsChanged: if (s && value == 0) s->processor.reset(); return 1;
        case effGetPlugCategory: return kPlugCategoryEffect;
        case effGetEffectName: if (ptr) { std::strncpy(static_cast<char*>(ptr), "MAONO Voice Studio", 63); return 1; } return 0;
        case effGetProductString: if (ptr) { std::strncpy(static_cast<char*>(ptr), "MAONO Voice Studio", 63); return 1; } return 0;
        case effGetVendorString: if (ptr) { std::strncpy(static_cast<char*>(ptr), "MAONO", 63); return 1; } return 0;
        case effGetVendorVersion: return 100;
        case effGetVstVersion: return 2400;
        case effGetParamName: {
            static const char* names[kParams] = {"60 Hz","120 Hz","250 Hz","500 Hz","1 kHz","2 kHz","4 kHz","8 kHz","12 kHz","16 kHz","High-pass","HP Frequency","Gate","Gate Threshold","Compressor","Comp Threshold","Limiter","Output"};
            if (ptr && value >= 0 && value < kParams) { std::strncpy(static_cast<char*>(ptr), names[value], 63); return 1; } return 0;
        }
        case effGetParamDisplay: if (ptr && s) { std::strncpy(static_cast<char*>(ptr), "", 63); return 1; } return 0;
        case effGetParamLabel: if (ptr) { std::strncpy(static_cast<char*>(ptr), "", 63); return 1; } return 0;
        case effCanDo: if (ptr) { const char* q = static_cast<const char*>(ptr); return (!std::strcmp(q,"plugAsChannelInsert") || !std::strcmp(q,"plugAsSend") || !std::strcmp(q,"x2in2out")) ? 1 : -1; } return -1;
        default: return 0;
    }
}
}

VST_EXPORT AEffect* VSTPluginMain(audioMasterCallback host) {
    auto* s = new Instance();
    s->host = host;
    s->processor.prepare(48000.0, 2);
    apply(s);
    s->effect.magic = kEffectMagic;
    s->effect.dispatcher = dispatcher;
    s->effect.process = nullptr;
    s->effect.setParameter = setParameter;
    s->effect.getParameter = getParameter;
    s->effect.numPrograms = 1;
    s->effect.numParams = kParams;
    s->effect.numInputs = 2;
    s->effect.numOutputs = 2;
    s->effect.flags = effFlagsCanReplacing;
    s->effect.object = s;
    s->effect.uniqueID = 'M'<<24 | 'A'<<16 | 'O'<<8 | 'N';
    s->effect.version = 100;
    s->effect.processReplacing = processReplacing;
    return &s->effect;
}
VST_EXPORT AEffect* main_macho(audioMasterCallback host) { return VSTPluginMain(host); }
