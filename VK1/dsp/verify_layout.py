#!/usr/bin/env python3
"""Verify VK1/dsp is the shared engine layout (no Xcode required)."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DSP = Path(__file__).resolve().parent

REQUIRED = [
    "circular.cpp",
    "circular.h",
    "circular_simd.cpp",
    "circular_simd.h",
    "dsp.cpp",
    "dsp.h",
    "envelope.cpp",
    "envelope.h",
    "JukeboxTypes.h",
    "oscillators.cpp",
    "oscillators.h",
    "oscillator_table.h",
    "outputs.h",
    "oversample.h",
    "oversample_simd.h",
    "properties.h",
    "resample_simd.cpp",
    "resample_simd.h",
    "simd.h",
    "tanh.h",
    "wavetables.cpp",
    "wavetables.h",
    "SOURCES.txt",
    "README.md",
    "MACOS_AUV3.md",
    "VK1DSP.xcconfig",
]

LEFTOVER_AU_DSP = [
    "dsp.cpp",
    "dsp.h",
    "wavetables.cpp",
    "tanh.h",
    "oscillator_table.h",
]

errors: list[str] = []


def check(cond: bool, msg: str) -> None:
    if not cond:
        errors.append(msg)


def main() -> int:
    for name in REQUIRED:
        check((DSP / name).is_file(), f"missing VK1/dsp/{name}")

    dsp_h = (DSP / "dsp.h").read_text(errors="replace")
    check(
        "void process(TJBox_AudioSample **out_samples, int buf_size, int total_frame_count);"
        in dsp_h,
        "dsp.h is missing the desktop process() signature",
    )
    check("void note(int startIndex, int midiNum, int velocity);" in dsp_h, "dsp.h missing note()")
    check("void transport(float beats);" in dsp_h, "dsp.h missing transport()")
    check("#define NUM_NOTES 64" in dsp_h, "canonical engine should be 64 voices")

    props = (DSP / "properties.h").read_text(errors="replace")
    check("#define FILTER_CIRCUIT_HQ 1" in props, "properties.h missing FILTER_CIRCUIT_HQ")
    check(
        "FILTER_CIRCUIT_NEWTON" in props,
        "properties.h should alias leftover AUv2 FILTER_CIRCUIT_NEWTON",
    )

    sources = (DSP / "SOURCES.txt").read_text()
    for unit in (
        "dsp.cpp",
        "envelope.cpp",
        "oscillators.cpp",
        "wavetables.cpp",
        "circular.cpp",
        "circular_simd.cpp",
        "resample_simd.cpp",
    ):
        check(unit in sources, f"SOURCES.txt missing {unit}")

    vst_pbx = ROOT / "VK1/macOSVST2Instrument/macOSVST2Instrument.xcodeproj/project.pbxproj"
    au_pbx = ROOT / "VK1/macOSAUInstrument/macOSAUInstrument.xcodeproj/project.pbxproj"
    vst_text = vst_pbx.read_text()
    au_text = au_pbx.read_text()
    check('path = ../dsp;' in vst_text, "macOS VST2 pbxproj missing VK1 DSP group path ../dsp")
    check("$(SRCROOT)/../dsp" in vst_text, "macOS VST2 missing HEADER_SEARCH_PATHS to ../dsp")
    check('path = ../dsp;' in au_text, "leftover AUv2 pbxproj missing VK1 DSP group path ../dsp")
    check("$(SRCROOT)/../dsp" in au_text, "leftover AUv2 missing HEADER_SEARCH_PATHS to ../dsp")

    au_fw = ROOT / "VK1/macOSAUInstrument/macOSAUInstrumentFramework"
    vst_synth = ROOT / "VK1/macOSVST2Instrument/VK-1 Viking Synthesizer"
    for name in LEFTOVER_AU_DSP:
        check(not (au_fw / name).exists(), f"leftover AUv2 still has local copy {name}")
        check(not (vst_synth / name).exists(), f"macOS VST2 still has local copy {name}")

    win_vcx = (ROOT / "VK1/windowsVST2Instrument/windowsVST2Instrument.vcxproj").read_text()
    check("..\\dsp\\tanh.h" in win_vcx or "../dsp/tanh.h" in win_vcx, "Windows VST missing shared tanh.h")
    check(
        "..\\dsp\\oscillator_table.h" in win_vcx or "../dsp/oscillator_table.h" in win_vcx,
        "Windows VST missing shared oscillator_table.h",
    )
    check(
        r"..\dsp" in win_vcx or "$(ProjectDir)..\\dsp" in win_vcx,
        "Windows VST missing AdditionalIncludeDirectories for VK1/dsp",
    )
    win_synth = ROOT / "VK1/windowsVST2Instrument/VK-1 Viking Synthesizer"
    check(not (win_synth / "tanh.h").exists(), "Windows VST still has local tanh.h")
    check(not (win_synth / "oscillator_table.h").exists(), "Windows VST still has local oscillator_table.h")

    ios_dsp = ROOT / "VK1/iOSAUInstrument/VikingFramework/dsp.h"
    ios_text = ios_dsp.read_text(errors="replace")
    check("#define NUM_NOTES 8" in ios_text, "iOS fork dsp.h should still be the 8-voice engine")
    check(
        "void process(TJBox_AudioSample **in_samples, TJBox_AudioSample **out_samples, int buf_size);"
        in ios_text,
        "iOS fork should keep its own process() signature until a dedicated migration",
    )

    # 24-char hex Xcode IDs for the new groups
    for pbx, ident in ((vst_text, "49D5F0000000000000000001"), (au_text, "49D5F0000000000000000002")):
        check(ident in pbx, f"missing group id {ident}")
        check(re.fullmatch(r"[0-9A-F]{24}", ident) is not None, f"id {ident} is not 24 hex chars")

    if errors:
        print("verify_layout: FAIL")
        for e in errors:
            print(f"  - {e}")
        return 1
    print("verify_layout: OK")
    print(f"  shared DSP: {DSP.relative_to(ROOT)} ({len(REQUIRED)} required files present)")
    print("  macOS VST2 + leftover AUv2 compile from VK1/dsp")
    print("  Windows VST shares tanh.h + oscillator_table.h")
    print("  iOS AUv3 remains a documented 8-voice fork")
    return 0


if __name__ == "__main__":
    sys.exit(main())
