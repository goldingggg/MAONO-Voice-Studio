#pragma once
#include <cstdint>

#if defined(_WIN32)
#define VST_EXPORT extern "C" __declspec(dllexport)
#else
#define VST_EXPORT extern "C" __attribute__((visibility("default")))
#endif

using VstInt32 = std::int32_t;
using VstIntPtr = std::intptr_t;
struct AEffect;
using audioMasterCallback = VstIntPtr (*)(AEffect*, VstInt32, VstInt32, VstIntPtr, void*, float);
using AEffectDispatcherProc = VstIntPtr (*)(AEffect*, VstInt32, VstInt32, VstIntPtr, void*, float);
using AEffectProcessProc = void (*)(AEffect*, float**, float**, VstInt32);
using AEffectSetParameterProc = void (*)(AEffect*, VstInt32, float);
using AEffectGetParameterProc = float (*)(AEffect*, VstInt32);

struct AEffect {
    VstInt32 magic;
    AEffectDispatcherProc dispatcher;
    AEffectProcessProc process;
    AEffectSetParameterProc setParameter;
    AEffectGetParameterProc getParameter;
    VstInt32 numPrograms, numParams, numInputs, numOutputs, flags;
    void* reserved1; void* reserved2;
    VstInt32 initialDelay;
    VstInt32 realQualities, offQualities;
    float ioRatio;
    void* object; void* user;
    VstInt32 uniqueID, version;
    AEffectProcessProc processReplacing;
    void* processDoubleReplacing;
    char future[56];
};

constexpr VstInt32 kEffectMagic = 0x56737450; // 'VstP'
constexpr VstInt32 effOpen = 0;
constexpr VstInt32 effClose = 1;
constexpr VstInt32 effGetParamLabel = 6;
constexpr VstInt32 effGetParamDisplay = 7;
constexpr VstInt32 effGetParamName = 8;
constexpr VstInt32 effSetSampleRate = 10;
constexpr VstInt32 effSetBlockSize = 11;
constexpr VstInt32 effMainsChanged = 12;
constexpr VstInt32 effGetPlugCategory = 35;
constexpr VstInt32 effGetEffectName = 45;
constexpr VstInt32 effGetVendorString = 47;
constexpr VstInt32 effGetProductString = 48;
constexpr VstInt32 effGetVendorVersion = 49;
constexpr VstInt32 effCanDo = 51;
constexpr VstInt32 effGetVstVersion = 58;
constexpr VstInt32 kPlugCategoryEffect = 1;
constexpr VstInt32 effFlagsCanReplacing = 1 << 4;
