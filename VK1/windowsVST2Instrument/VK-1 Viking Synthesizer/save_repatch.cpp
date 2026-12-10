#include <windows.h>
#include <CommCtrl.h>
#include <shlwapi.h>
#include <xmllite.h>
#include <mutex>
#include "../../../VST2_SDK/public.sdk/source/vst2.x/aeffeditor.h"
#include "knob.h"
#include "popup.h"
#include "editor.h"
#include "vstxsynth.h"
#include "parameters.h"

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "xmllite.lib")

bool editor_t::saveRepatch(const char *path) {
	HRESULT hr = S_OK;
	IStream *pOutFileStream = NULL;
	IXmlWriter *pWriter = NULL;

	WCHAR propertyValue[100];

	//Open writeable output stream
	if (FAILED(hr = SHCreateStreamOnFile(path, STGM_CREATE | STGM_WRITE, &pOutFileStream))) goto Failure;
	if (FAILED(hr = CreateXmlWriter(__uuidof(IXmlWriter), (void**)&pWriter, NULL))) goto Failure;
	if (FAILED(hr = pWriter->SetOutput(pOutFileStream))) goto Failure;
	if (FAILED(hr = pWriter->SetProperty(XmlWriterProperty_Indent, TRUE))) goto Failure;
	if (FAILED(hr = pWriter->WriteStartDocument(XmlStandalone_Omit))) goto Failure;

	// patch
	if (FAILED(hr = pWriter->WriteStartElement(NULL, L"JukeboxPatch", NULL))) goto Failure;
	if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"version", NULL, L"1.0"))) goto Failure;

	if (FAILED(hr = pWriter->WriteStartElement(NULL, L"DeviceNameInEnglish", NULL))) goto Failure;
	if (FAILED(hr = pWriter->WriteString(L"Blamsoft Viking"))) goto Failure;
	if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

	if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Properties", NULL))) goto Failure;
	if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"deviceProductID", NULL, L"com.blamsoft.Viking"))) goto Failure;
	if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"deviceVersion", NULL, L"1.0.0"))) goto Failure;

	if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Object", NULL))) goto Failure;
	if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"name", NULL, L"custom_properties"))) goto Failure;

	// properties
	// %GENERATE%
    // pitch_range
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"pitch_range"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", pitch_range_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // lfo_rate_normal
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"lfo_rate_normal"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", lfo_rate_normal_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // lfo_rate_synced
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"lfo_rate_synced"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", lfo_rate_synced_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // lfo_sync
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"lfo_sync"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", lfo_sync_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // fine_tune
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"fine_tune"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", fine_tune_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // glide_rate
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"glide_rate"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", glide_rate_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_source
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_source"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (mw_source_knob->steppedValue > 3) {
        swprintf(propertyValue, 100, L"%d", mw_source_knob->steppedValue + 1);
    }
    else {
        swprintf(propertyValue, 100, L"%d", mw_source_knob->steppedValue);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_destination
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_destination"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", mw_destination_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_shaping
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_shaping"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", mw_shaping_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_amount
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_amount"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", mw_amount_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_source
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_source"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (on_source_knob->steppedValue > 3) {
        swprintf(propertyValue, 100, L"%d", on_source_knob->steppedValue + 1);
    }
    else {
        swprintf(propertyValue, 100, L"%d", on_source_knob->steppedValue);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_destination
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_destination"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", on_destination_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_shaping
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_shaping"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", on_shaping_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_amount
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_amount"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", on_amount_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc1_octave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc1_octave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc1_octave_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc1_wave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc1_wave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc1_wave_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // one_two_sync
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"one_two_sync"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", one_two_sync_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_freq_normal
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_freq_normal"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (osc2_freq_sensitivity_knob->steppedValue == 2) {
        swprintf(propertyValue, 100, L"%f", (float)osc2_freq_semitones_knob->steppedValue/14);
    }
    else {
        swprintf(propertyValue, 100, L"%f", osc2_freq_normal_knob->knobValue);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_freq_sensitive
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_freq_sensitive"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc2_freq_sensitive_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_octave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_octave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc2_octave_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_wave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_wave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc2_wave_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_freq_normal
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_freq_normal"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (osc3_freq_sensitivity_knob->steppedValue == 2) {
        swprintf(propertyValue, 100, L"%f", (float)osc3_freq_semitones_knob->steppedValue/14);
    }
    else {
        swprintf(propertyValue, 100, L"%f", osc3_freq_normal_knob->knobValue);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_freq_sensitive
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_freq_sensitive"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc3_freq_sensitive_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_octave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_octave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc3_octave_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_wave
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_wave"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc3_wave_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // three_one_fm
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"three_one_fm"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", three_one_fm_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // three_kb_control
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"three_kb_control"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", three_kb_control_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // three_frequency
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"three_frequency"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", three_frequency_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc1_mix
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc1_mix"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc1_mix_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc1_on
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc1_on"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc1_on_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_mix
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_mix"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc2_mix_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_on
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_on"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc2_on_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_mix
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_mix"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", osc3_mix_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_on
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_on"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", osc3_on_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // noise_mix
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"noise_mix"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", noise_mix_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // noise_on
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"noise_on"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", noise_on_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // cutoff
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"cutoff"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", cutoff_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // spacing
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"spacing"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", spacing_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // resonance
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"resonance"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", resonance_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // kb_cont_amount
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"kb_cont_amount"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", kb_cont_amount_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mode
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mode"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", mode_knob->steppedValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_attack
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_attack"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", filter_attack_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_decay
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_decay"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", filter_decay_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_sustain
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_sustain"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", filter_sustain_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_release
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_release"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", filter_release_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_amount
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_amount"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", filter_amount_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // volume_attack
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"volume_attack"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", volume_attack_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // volume_decay
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"volume_decay"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", volume_decay_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // volume_sustain
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"volume_sustain"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", volume_sustain_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // volume_release
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"volume_release"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", volume_release_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // master_volume
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"master_volume"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", master_volume_knob->knobValue);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_pgm_source
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_pgm_source"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", mw_pgm_source_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_pgm_dest
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_pgm_dest"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (mw_pgm_dest_popup->selectedItem > 3) {
        swprintf(propertyValue, 100, L"%d", mw_pgm_dest_popup->selectedItem + 1);
    }
    else {
        swprintf(propertyValue, 100, L"%d", mw_pgm_dest_popup->selectedItem);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // mw_pgm_shaping
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"mw_pgm_shaping"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (mw_pgm_shaping_popup->selectedItem > 17) {
        swprintf(propertyValue, 100, L"%d", mw_pgm_shaping_popup->selectedItem + 3);
    }
    else if (mw_pgm_shaping_popup->selectedItem > 4) {
        swprintf(propertyValue, 100, L"%d", mw_pgm_shaping_popup->selectedItem + 2);
    }
    else {
        swprintf(propertyValue, 100, L"%d", mw_pgm_shaping_popup->selectedItem);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_pgm_source
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_pgm_source"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", on_pgm_source_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_pgm_dest
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_pgm_dest"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (on_pgm_dest_popup->selectedItem > 3) {
        swprintf(propertyValue, 100, L"%d", on_pgm_dest_popup->selectedItem + 1);
    }
    else {
        swprintf(propertyValue, 100, L"%d", on_pgm_dest_popup->selectedItem);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // on_pgm_shaping
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"on_pgm_shaping"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    if (on_pgm_shaping_popup->selectedItem > 17) {
        swprintf(propertyValue, 100, L"%d", on_pgm_shaping_popup->selectedItem + 3);
    }
    else if (on_pgm_shaping_popup->selectedItem > 4) {
        swprintf(propertyValue, 100, L"%d", on_pgm_shaping_popup->selectedItem + 2);
    }
    else {
        swprintf(propertyValue, 100, L"%d", on_pgm_shaping_popup->selectedItem);
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // lp_poles
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"lp_poles"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", lp_poles_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // hp_poles
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"hp_poles"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", hp_poles_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // filter_circuit
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"filter_circuit"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", filter_circuit_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // noise_circuit
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"noise_circuit"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", noise_circuit_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // gate
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"gate"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", gate_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // kb_mode
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"kb_mode"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", kb_mode_popup->selectedItem);
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_freq_sensitivity
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_freq_sensitivity"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"boolean"))) goto Failure;
    if (osc2_freq_sensitivity_knob->steppedValue == 1) {
        swprintf(propertyValue, 100, L"true");
    }
    else {
        swprintf(propertyValue, 100, L"false");
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_freq_sensitivity
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_freq_sensitivity"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"boolean"))) goto Failure;
    if (osc3_freq_sensitivity_knob->steppedValue == 1) {
        swprintf(propertyValue, 100, L"true");
    }
    else {
        swprintf(propertyValue, 100, L"false");
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // release_on
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"release_on"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"boolean"))) goto Failure;
    if (release_on_knob->steppedValue == 1) {
        swprintf(propertyValue, 100, L"true");
    }
    else {
        swprintf(propertyValue, 100, L"false");
    }
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc1_stretch
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc1_stretch"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", ((VstXSynth*)effect)->getParameter(OSC1_STRETCH));
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc2_stretch
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc2_stretch"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", ((VstXSynth*)effect)->getParameter(OSC2_STRETCH));
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // osc3_stretch
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"osc3_stretch"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%f", ((VstXSynth*)effect)->getParameter(OSC3_STRETCH));
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

    // drift_amount
    if (FAILED(hr = pWriter->WriteStartElement(NULL, L"Value", NULL))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"property", NULL, L"drift_amount"))) goto Failure;
    if (FAILED(hr = pWriter->WriteAttributeString(NULL, L"type", NULL, L"number"))) goto Failure;
    swprintf(propertyValue, 100, L"%d", (int)(127*((VstXSynth*)effect)->getParameter(DRIFT_AMOUNT) + 0.5f));
    if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;
    if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

	// %END_GENERATE%

	if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;
	if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;
	if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;

	// WriteEndDocument closes any open elements or attributes
	if (FAILED(hr = pWriter->WriteEndDocument())) goto Failure;
	if (FAILED(hr = pWriter->Flush())) goto Failure;

	// Success
	if (pOutFileStream) {
		pOutFileStream->Release();
		pOutFileStream = NULL;
	}
	if (pWriter) {
		pWriter->Release();
		pWriter = NULL;
	}
	return true;

Failure:
	if (pOutFileStream) {
		pOutFileStream->Release();
		pOutFileStream = NULL;
	}
	if (pWriter) {
		pWriter->Release();
		pWriter = NULL;
	}
	return false;
}
