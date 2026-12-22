# MAONO Voice Studio

Windows x64 VST2-compatible effect module built around the included MAONO DSP engine.

## Build
Run the `Build MAONO Voice Studio (Windows x64)` GitHub Actions workflow. Download the
`MAONO-Voice-Studio-VST2-Windows-x64` artifact; it contains `MAONOVoiceStudio.dll`.

Copy the DLL to the VST plug-in folder configured for your Equalizer APO VST support,
then add it through the VST plug-in configuration. The plug-in currently exposes 10 EQ
bands, high-pass filter, gate, compressor, limiter, and output level as host parameters.

This is a minimal VST2 ABI wrapper and has not yet been validated against every host.
The VST2 format/host compatibility may vary; test it in Equalizer APO before relying on it.
