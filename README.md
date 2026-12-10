# VK-1 Viking Synthesizer (VST2 plug-in)

Blamsoft's own source code for the **VK-1 Viking Synthesizer** VST2 instrument plug-in for macOS and Windows, by [Blamsoft, Inc.](https://blamsoft.com), released under the MIT license.

VK-1 Viking Synthesizer is a virtual analog synthesizer. The same instrument is also available as a Reason Rack Extension (see [Blamsoft-VK1-RE](https://github.com/Blamsoft/Blamsoft-VK1-RE)) and an iOS Audio Unit (see [Blamsoft-VikingSynth-AUv3](https://github.com/Blamsoft/Blamsoft-VikingSynth-AUv3)).

## License

Blamsoft's code in this repository is released under the [MIT License](LICENSE). The Blamsoft name and logos are trademarks of Blamsoft, Inc.; the license covers the code, not the trademarks.

Third-party code: `VK1/windowsVST2Instrument/VK-1 Viking Synthesizer/kiss_fft*.c/.h` and `_kiss_fft_guts.h` are **KISS FFT** by Mark Borgerding (BSD license); their notices are kept in the files. `JukeboxTypes.h` is a small Blamsoft-written header with a few typedefs, not a Reason Studios SDK file.

## This repository does not build on its own

The plug-in was built on Steinberg's VST 2.4 SDK, and the VST plug-in wrapper started from Steinberg's "VstXSynth" SDK example. Steinberg's SDK and its example code can't be redistributed, so **these files were left out**:

- The whole Steinberg VST 2.4 SDK (`pluginterfaces/vst2.x/*`, `public.sdk/source/vst2.x/*`). The projects expect it in a folder named `VST2_SDK` at the root of this repository (ignored by git).
- `vstxsynth.cpp`, `vstxsynth.h`, `vstxsynth_process.cpp` and `gmnames.h` (in both the macOS and Windows folders). These carry Steinberg's "VST 2.x SDK Samples" header. They contain the `AudioEffectX` plug-in class that connects the Blamsoft engine to the VST host, so you have to write that class yourself (or port the engine to another plug-in format) before the projects build.

Steinberg no longer offers the VST 2 SDK to new developers. If you want to use this code today, porting the engine (`VK1/dsp`) to a current format such as VST3, CLAP or AUv3 is likely the easier path.

Also left out: the GUI bitmap images (`Images/` folders; rendered from the Rack Extension's 3D GUI), Visual Studio and Xcode user/cache files, build output, and the Windows `.aps` resource cache. The Windows resource script still lists the images, so it needs your own images or edits.

## Repository layout

The layout mirrors Blamsoft's internal source tree, so the relative paths inside the projects keep working.

```
VK1/dsp/                     shared VK-1 synthesis engine (wavetables, SIMD, voices); see VK1/dsp/README.md
VK1/macOSVST2Instrument/     macOS VST2 project (Xcode), Swift/AppKit editor, Lua definitions and generator scripts
VK1/windowsVST2Instrument/   Windows VST2 project (Visual Studio), Win32/GDI+ editor, engine copy and generator scripts
```

## Building (after you supply the missing pieces)

1. Get the Steinberg VST 2.4 SDK under its own license and put it in `VST2_SDK/` at the root of this repository.
2. Write the missing `AudioEffectX` wrapper (`vstxsynth.*`), using the calls in `bridge.mm`, `editor.*` and `vstxsynth_programs.cpp` as the guide.
3. macOS: open `VK1/macOSVST2Instrument/macOSVST2Instrument.xcodeproj` in Xcode and build the "VK-1 Viking Synthesizer" scheme. The `install` script copies the built `.vst` into `~/Library/Audio/Plug-Ins/VST/`.
4. Windows: open `VK1/windowsVST2Instrument/windowsVST2Instrument.sln` in Visual Studio and build the Release configuration.

The Perl scripts (`generate_vst.pl`, `generate_presets.pl`, `generate_re.pl`, `layout.pl`) generate parameter tables and presets from the Lua device definitions.

## Support and contributions

This code is published as-is, without warranty (see [LICENSE](LICENSE)). Questions: https://blamsoft.com
