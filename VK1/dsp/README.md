# VK-1 shared DSP

Single source of truth for the VK-1 Viking Synthesizer engine.

This folder is the **desktop / Apple engine** (wavetables, SIMD, 64 voices) that
ships in macOS VST2. The 2022 macOS AUv3 (`Blamsoft/VK1AUv3`) must compile these
files — do not copy them, and do not add a third Audio Unit implementation.

## Public engine API (`dsp_t`)

Hosts own `data_t` (parameters) and `outputs_t` (meters / CV), then call:

```cpp
dsp_t(data_t *properties, outputs_t *outputs);
~dsp_t();
void reset();
void init(const dsp_t *prev);   // cross-fade / topology change
void process(TJBox_AudioSample **out_samples, int buf_size, int total_frame_count);
void note(int startIndex, int midiNum, int velocity);
void transport(float beats);
```

`process()` is output-only (instrument). MIDI / tempo belong in the host wrapper
(`VikingDSPKernel`, `MyDSPKernel`, VST `vstxsynth_*`, or the 2022 AUv3 kernel).

Types come from:

| Header | Role |
| --- | --- |
| `JukeboxTypes.h` | `TJBox_Float32` / `TJBox_AudioSample` |
| `properties.h` | `data_t` parameter block |
| `outputs.h` | `outputs_t` |
| `dsp.h` | `dsp_t` |

Quoted includes (`#include "dsp.h"`) require **`VK1/dsp` on the header search path**.

## Compile units

See `SOURCES.txt`. Apple hosts also need **Accelerate.framework** (wavetables /
`dsp.cpp` / `oscillators.cpp` call vDSP).

## Who consumes this folder

| Host | Status |
| --- | --- |
| `VK1/macOSVST2Instrument` | Compiles `VK1/dsp` (canonical Mac VST2) |
| `VK1/macOSAUInstrument` | Compiles `VK1/dsp`. **Leftover AUv2** — keep for reference, not the Mac AU to ship |
| `Blamsoft/VK1AUv3` | **Mac AUv3 to keep.** Follow-up: point Xcode at this folder (see `MACOS_AUV3.md`) |
| `VK1/windowsVST2Instrument` | Shares `tanh.h` + `oscillator_table.h`; remaining sources are a Windows port (kiss_fft wavetables, no Accelerate) |
| `VK1/iOSAUInstrument` | **Reduced fork** (8 voices, BLEP oscillators inlined in `dsp.cpp`, different `process()`). Do not silently swap onto this engine |
| `VK1/RackExtension` | Reason RE copy (256 voices). Not retargeted in this change |

## Layout rule

Edit engine code **only** in `VK1/dsp/`. Host wrappers may include these headers
and compile these `.cpp` files; they must not keep a second copy of them.
