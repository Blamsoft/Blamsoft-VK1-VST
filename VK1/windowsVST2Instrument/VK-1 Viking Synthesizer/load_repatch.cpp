#include <windows.h>
#include <CommCtrl.h>
#include <shlwapi.h>
#include <xmllite.h>
#include "../../../VST2_SDK/public.sdk/source/vst2.x/aeffeditor.h"
#include "editor.h"
#include "parameters.h"

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "xmllite.lib")

void WriteDebug(const WCHAR *s, ...) {
	WCHAR debugString[800];
	va_list arglist;
	va_start(arglist, s);
	_vsnwprintf_s(debugString, 800, s, arglist);
	va_end(arglist);
	::OutputDebugStringW(debugString);
}

bool editor_t::loadRepatch(const char *path) {
	HRESULT hr = S_OK;
	IStream *pFileStream = NULL;
	IXmlReader *pReader = NULL;
	XmlNodeType nodeType;
	const WCHAR* pwszPrefix;
	const WCHAR* pwszLocalName;
	const WCHAR* pwszValue;
	UINT cwchPrefix;

	bool deviceProductIDMatch = false;
	WCHAR propertyName[100];
	swprintf(propertyName, 100, L"");

	if (FAILED(hr = SHCreateStreamOnFile(path, STGM_READ, &pFileStream))) goto Failure;
	if (FAILED(hr = CreateXmlReader(__uuidof(IXmlReader), (void**)&pReader, NULL))) goto Failure;
	if (FAILED(hr = pReader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit))) goto Failure;
	if (FAILED(hr = pReader->SetInput(pFileStream))) goto Failure;

	//read until there are no more nodes
	while (S_OK == (hr = pReader->Read(&nodeType))) {
		switch (nodeType)
		{
		case XmlNodeType_XmlDeclaration:
			break;
		case XmlNodeType_Element:
			if (FAILED(hr = pReader->GetPrefix(&pwszPrefix, &cwchPrefix))) goto Failure;
			if (FAILED(hr = pReader->GetLocalName(&pwszLocalName, NULL)))  goto Failure;
			WriteDebug(L"Element: %s\n", pwszLocalName);
			while (TRUE) {
				if (S_OK != pReader->MoveToNextAttribute()) {
					break;
				}
				if (!pReader->IsDefault()) {
					UINT cwchPrefix;
					if (FAILED(hr = pReader->GetPrefix(&pwszPrefix, &cwchPrefix))) goto Failure;
					if (FAILED(hr = pReader->GetLocalName(&pwszLocalName, NULL))) goto Failure;
					if (FAILED(hr = pReader->GetValue(&pwszValue, NULL))) goto Failure;
					WriteDebug(L"Attr: %s=\"%s\"\n", pwszLocalName, pwszValue);
					if (wcscmp(pwszLocalName, L"deviceProductID") == 0) {
						if (wcscmp(pwszValue, L"com.blamsoft.Viking") == 0) {
							deviceProductIDMatch = true;
						}
					}
					if (wcscmp(pwszLocalName, L"property") == 0) {
						wcscpy(propertyName, pwszValue);
					}
				}
			}
			break;
		case XmlNodeType_EndElement:
			break;
		case XmlNodeType_Text:
			if (FAILED(hr = pReader->GetValue(&pwszValue, NULL))) goto Failure;
			WCHAR trim[] = L" \t\n";
			StrTrimW((LPWSTR)pwszValue, trim);
			WriteDebug(L"Property: %s, Value: >%s<\n", propertyName, pwszValue);
			float value = (float)wcstod(pwszValue, NULL);
			if (wcscmp(pwszValue, L"true") == 0) {
				value = 1.0f;
			}
			if (wcscmp(propertyName, L"mw_source") == 0) {
				if (value > 4) {
					value -= 1;
				}
			}
			if (wcscmp(propertyName, L"on_source") == 0) {
				if (value > 4) {
					value -= 1;
				}
			}
			if (wcscmp(propertyName, L"mw_pgm_dest") == 0) {
				if (value > 4) {
					value -= 1;
				}
			}
			if (wcscmp(propertyName, L"on_pgm_dest") == 0) {
				if (value > 4) {
					value -= 1;
				}
			}
			if (wcscmp(propertyName, L"mw_pgm_shaping") == 0) {
				if (value > 20) {
					value -= 1;
				}
				if (value > 6) {
					value -= 2;
				}
			}
			if (wcscmp(propertyName, L"on_pgm_shaping") == 0) {
				if (value > 20) {
					value -= 1;
				}
				if (value > 6) {
					value -= 2;
				}
			}
			// %GENERATE%
            if (wcscmp(propertyName, L"pitch_range") == 0) {
                setParameter(PITCH_RANGE, value/(24-1));
            }
            if (wcscmp(propertyName, L"pitch_bend") == 0) {
                setParameter(PITCH_BEND, value);
            }
            if (wcscmp(propertyName, L"mod_wheel") == 0) {
                setParameter(MOD_WHEEL, value);
            }
            if (wcscmp(propertyName, L"lfo_rate_normal") == 0) {
                setParameter(LFO_RATE_NORMAL, value);
            }
            if (wcscmp(propertyName, L"lfo_rate_synced") == 0) {
                setParameter(LFO_RATE_SYNCED, value/(20-1));
            }
            if (wcscmp(propertyName, L"lfo_sync") == 0) {
                setParameter(LFO_SYNC, value/(4-1));
            }
            if (wcscmp(propertyName, L"fine_tune") == 0) {
                setParameter(FINE_TUNE, value);
            }
            if (wcscmp(propertyName, L"glide_rate") == 0) {
                setParameter(GLIDE_RATE, value);
            }
            if (wcscmp(propertyName, L"mw_source") == 0) {
                setParameter(MW_SOURCE, value/(5-1));
            }
            if (wcscmp(propertyName, L"mw_destination") == 0) {
                setParameter(MW_DESTINATION, value/(6-1));
            }
            if (wcscmp(propertyName, L"mw_shaping") == 0) {
                setParameter(MW_SHAPING, value/(4-1));
            }
            if (wcscmp(propertyName, L"mw_amount") == 0) {
                setParameter(MW_AMOUNT, value);
            }
            if (wcscmp(propertyName, L"on_source") == 0) {
                setParameter(ON_SOURCE, value/(5-1));
            }
            if (wcscmp(propertyName, L"on_destination") == 0) {
                setParameter(ON_DESTINATION, value/(6-1));
            }
            if (wcscmp(propertyName, L"on_shaping") == 0) {
                setParameter(ON_SHAPING, value/(4-1));
            }
            if (wcscmp(propertyName, L"on_amount") == 0) {
                setParameter(ON_AMOUNT, value);
            }
            if (wcscmp(propertyName, L"osc1_octave") == 0) {
                setParameter(OSC1_OCTAVE, value/(6-1));
            }
            if (wcscmp(propertyName, L"osc1_wave") == 0) {
                setParameter(OSC1_WAVE, value);
            }
            if (wcscmp(propertyName, L"one_two_sync") == 0) {
                setParameter(ONE_TWO_SYNC, value/(2-1));
            }
            if (wcscmp(propertyName, L"osc2_freq_normal") == 0) {
                setParameter(OSC2_FREQ_NORMAL, value);
            }
            if (wcscmp(propertyName, L"osc2_freq_sensitive") == 0) {
                setParameter(OSC2_FREQ_SENSITIVE, value);
            }
            if (wcscmp(propertyName, L"osc2_freq_semitones") == 0) {
                setParameter(OSC2_FREQ_SEMITONES, (value - -7)/14);
            }
            if (wcscmp(propertyName, L"osc2_octave") == 0) {
                setParameter(OSC2_OCTAVE, value/(6-1));
            }
            if (wcscmp(propertyName, L"osc2_wave") == 0) {
                setParameter(OSC2_WAVE, value);
            }
            if (wcscmp(propertyName, L"osc3_freq_normal") == 0) {
                setParameter(OSC3_FREQ_NORMAL, value);
            }
            if (wcscmp(propertyName, L"osc3_freq_sensitive") == 0) {
                setParameter(OSC3_FREQ_SENSITIVE, value);
            }
            if (wcscmp(propertyName, L"osc3_freq_semitones") == 0) {
                setParameter(OSC3_FREQ_SEMITONES, (value - -7)/14);
            }
            if (wcscmp(propertyName, L"osc3_octave") == 0) {
                setParameter(OSC3_OCTAVE, value/(6-1));
            }
            if (wcscmp(propertyName, L"osc3_wave") == 0) {
                setParameter(OSC3_WAVE, value);
            }
            if (wcscmp(propertyName, L"three_one_fm") == 0) {
                setParameter(THREE_ONE_FM, value/(2-1));
            }
            if (wcscmp(propertyName, L"three_kb_control") == 0) {
                setParameter(THREE_KB_CONTROL, value/(2-1));
            }
            if (wcscmp(propertyName, L"three_frequency") == 0) {
                setParameter(THREE_FREQUENCY, value/(2-1));
            }
            if (wcscmp(propertyName, L"osc1_mix") == 0) {
                setParameter(OSC1_MIX, value);
            }
            if (wcscmp(propertyName, L"osc1_on") == 0) {
                setParameter(OSC1_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"osc2_mix") == 0) {
                setParameter(OSC2_MIX, value);
            }
            if (wcscmp(propertyName, L"osc2_on") == 0) {
                setParameter(OSC2_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"osc3_mix") == 0) {
                setParameter(OSC3_MIX, value);
            }
            if (wcscmp(propertyName, L"osc3_on") == 0) {
                setParameter(OSC3_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"noise_mix") == 0) {
                setParameter(NOISE_MIX, value);
            }
            if (wcscmp(propertyName, L"noise_on") == 0) {
                setParameter(NOISE_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"cutoff") == 0) {
                setParameter(CUTOFF, value);
            }
            if (wcscmp(propertyName, L"spacing") == 0) {
                setParameter(SPACING, value);
            }
            if (wcscmp(propertyName, L"resonance") == 0) {
                setParameter(RESONANCE, value);
            }
            if (wcscmp(propertyName, L"resonance_compensation") == 0) {
                setParameter(RESONANCE_COMPENSATION, value);
            }
            if (wcscmp(propertyName, L"kb_cont_amount") == 0) {
                setParameter(KB_CONT_AMOUNT, value);
            }
            if (wcscmp(propertyName, L"mode") == 0) {
                setParameter(MODE, value/(2-1));
            }
            if (wcscmp(propertyName, L"filter_attack") == 0) {
                setParameter(FILTER_ATTACK, value);
            }
            if (wcscmp(propertyName, L"filter_decay") == 0) {
                setParameter(FILTER_DECAY, value);
            }
            if (wcscmp(propertyName, L"filter_sustain") == 0) {
                setParameter(FILTER_SUSTAIN, value);
            }
            if (wcscmp(propertyName, L"filter_release") == 0) {
                setParameter(FILTER_RELEASE, value);
            }
            if (wcscmp(propertyName, L"filter_amount") == 0) {
                setParameter(FILTER_AMOUNT, value);
            }
            if (wcscmp(propertyName, L"volume_attack") == 0) {
                setParameter(VOLUME_ATTACK, value);
            }
            if (wcscmp(propertyName, L"volume_decay") == 0) {
                setParameter(VOLUME_DECAY, value);
            }
            if (wcscmp(propertyName, L"volume_sustain") == 0) {
                setParameter(VOLUME_SUSTAIN, value);
            }
            if (wcscmp(propertyName, L"volume_release") == 0) {
                setParameter(VOLUME_RELEASE, value);
            }
            if (wcscmp(propertyName, L"master_volume") == 0) {
                setParameter(MASTER_VOLUME, value);
            }
            if (wcscmp(propertyName, L"mw_pgm_source") == 0) {
                setParameter(MW_PGM_SOURCE, value/(15-1));
            }
            if (wcscmp(propertyName, L"mw_pgm_dest") == 0) {
                setParameter(MW_PGM_DEST, value/(9-1));
            }
            if (wcscmp(propertyName, L"mw_pgm_shaping") == 0) {
                setParameter(MW_PGM_SHAPING, value/(36-1));
            }
            if (wcscmp(propertyName, L"on_pgm_source") == 0) {
                setParameter(ON_PGM_SOURCE, value/(15-1));
            }
            if (wcscmp(propertyName, L"on_pgm_dest") == 0) {
                setParameter(ON_PGM_DEST, value/(9-1));
            }
            if (wcscmp(propertyName, L"on_pgm_shaping") == 0) {
                setParameter(ON_PGM_SHAPING, value/(36-1));
            }
            if (wcscmp(propertyName, L"lp_poles") == 0) {
                setParameter(LP_POLES, value/(4-1));
            }
            if (wcscmp(propertyName, L"hp_poles") == 0) {
                setParameter(HP_POLES, value/(4-1));
            }
            if (wcscmp(propertyName, L"filter_circuit") == 0) {
                setParameter(FILTER_CIRCUIT, value/(6-1));
            }
            if (wcscmp(propertyName, L"noise_circuit") == 0) {
                setParameter(NOISE_CIRCUIT, value/(3-1));
            }
            if (wcscmp(propertyName, L"gate") == 0) {
                setParameter(GATE, value/(3-1));
            }
            if (wcscmp(propertyName, L"kb_mode") == 0) {
                setParameter(KB_MODE, value/(4-1));
            }
            if (wcscmp(propertyName, L"osc2_freq_sensitivity") == 0) {
                setParameter(OSC2_FREQ_SENSITIVITY, value/(3-1));
            }
            if (wcscmp(propertyName, L"osc3_freq_sensitivity") == 0) {
                setParameter(OSC3_FREQ_SENSITIVITY, value/(3-1));
            }
            if (wcscmp(propertyName, L"glide_on") == 0) {
                setParameter(GLIDE_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"release_on") == 0) {
                setParameter(RELEASE_ON, value/(2-1));
            }
            if (wcscmp(propertyName, L"osc1_stretch") == 0) {
                setParameter(OSC1_STRETCH, value);
            }
            if (wcscmp(propertyName, L"osc2_stretch") == 0) {
                setParameter(OSC2_STRETCH, value);
            }
            if (wcscmp(propertyName, L"osc3_stretch") == 0) {
                setParameter(OSC3_STRETCH, value);
            }
            if (wcscmp(propertyName, L"drift_amount") == 0) {
                setParameter(DRIFT_AMOUNT, (value - 0)/127);
            }
			// %END_GENERATE%
			break;
		}
	}
	if (!deviceProductIDMatch) {
		goto Failure;
	}

	// Success
	if (pFileStream) {
		pFileStream->Release();
		pFileStream = NULL;
	}
	if (pReader) {
		pReader->Release();
		pReader = NULL;
	}
	return true;

	Failure:
	if (pFileStream) {
		pFileStream->Release();
		pFileStream = NULL;
	}
	if (pReader) {
		pReader->Release();
		pReader = NULL;
	}
	return false;
}
