# MAONO Voice Studio

A low-latency voice-processing plug-in project for the MAONO PD200X USB microphone.

## Target
- Windows x64
- VST2 plug-in format for Equalizer APO 1.4.2
- Tone controls and dynamics processing; Auto-Tune is a separate optional feature and is not part of the basic signal path.

## Build
The GitHub Actions workflow in `.github/workflows/build-windows.yml` builds the project on a Windows runner and publishes build output as an artifact.

**Important:** This is a source/build project, not a prebuilt DLL. A DLL should only be treated as ready after a successful Actions run and testing in the intended host. VST2 SDK availability/licensing and framework support can affect whether the workflow can produce a VST2 binary.

## Audio notes
Start with conservative bass settings. The PD200X is a dynamic mic and close speaking distance naturally increases bass (proximity effect). Avoid excessive gate thresholds, which can clip the beginnings/endings of words.
