# Follow-up: point VK1AUv3 at this DSP

The 2022 macOS AUv3 lives in the private sibling repo
`https://github.com/Blamsoft/VK1AUv3` (default branch `master`, merge
`36e281f` / PR #1). That repo is the **Mac AUv3 to keep**.
`VK1/macOSAUInstrument` is leftover AUv2.

This Cloud Agent token could only see `Blamsoft/Blamsoft`. Clone and
`gh repo view Blamsoft/VK1AUv3` both returned **repository not found**, so
the AUv3 Xcode project was not edited here. Keep both repos **private**.

`VK1AUv3` is expected to have `docs/MONOREPO_INTEGRATION.md` describing how
to point DSP at `VK1/`. Apply that doc against **this** folder
(`Blamsoft/VK1/dsp`), not `iOSAUInstrument` and not a local copy.

## Exact wiring (once VK1AUv3 is readable)

1. Clone as a sibling of this monorepo:
   ```
   .../Blamsoft/     (this repo)
     VK1/dsp/
   .../VK1AUv3/      (AUv3 wrapper only)
   ```
2. In the AUv3 Xcode project:
   - Add a group **VK1 DSP** with path `../Blamsoft/VK1/dsp` (or
     `$(VK1_DSP_ROOT)`).
   - Compile every file listed in `SOURCES.txt` from that group.
   - Set `VK1_DSP_ROOT = $(SRCROOT)/../Blamsoft/VK1/dsp` and include
     `VK1/dsp/VK1DSP.xcconfig` (or copy those two search-path settings).
   - Link **Accelerate.framework**.
   - **Delete** any local copies of `dsp.cpp` / `dsp.h` / wavetables /
     `tanh.h` / `oscillator_table.h` / envelopes / oscillators / circular /
     oversample / simd.
3. Host kernel (`DSPKernel` / `AUAudioUnit`) stays in VK1AUv3. It must call
   the desktop `dsp_t` API:
   ```cpp
   process(TJBox_AudioSample **out_samples, int buf_size, int total_frame_count);
   note(int startIndex, int midiNum, int velocity);
   transport(float beats);
   ```
   If the 2022 project still uses the iOS signature
   `process(in_samples, out_samples, buf_size)`, change the **wrapper**, not
   `VK1/dsp`.
4. Do **not** resurrect `VK1/macOSAUInstrument` as the shipping Mac AU.
5. Do **not** create a third AU implementation in this monorepo.
6. After wiring, build the AUv3 in Xcode on a Mac and confirm a note-on
   produces audio with a stock VK-1 patch (this Linux VM cannot compile
   Xcode).

## Optional later (same engine, not a new synth)

- iOS AUv3: migrate `VikingFramework` onto `VK1/dsp` (voice count, wavetables,
  `process()` signature). Treat as a separate, tested change.
- Windows VST2: remaining sources besides `tanh.h` / `oscillator_table.h`
  still use kiss_fft instead of Accelerate.
- Rack Extension: still a local copy (`NUM_NOTES` 256).
