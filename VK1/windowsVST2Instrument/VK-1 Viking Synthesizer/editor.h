//
//  editor.hpp
//  windowsVST2Instrument
//
//  Created by Andrew John Best on 9/17/17.
//
//

#ifndef editor_hpp
#define editor_hpp

#define WIDTH 1024
#define HEIGHT 564
#define IDT_TIMER_TOOLTIP 0

#include <stdio.h>

class editor_t : AEffEditor
{
private:
	// %GENERATE%
    class popup_t *pitch_range_popup;
    class knob_t *pitch_bend_knob;
    class knob_t *mod_wheel_knob;
    class knob_t *lfo_rate_normal_knob;
    class knob_t *lfo_rate_synced_knob;
    class knob_t *lfo_sync_knob;
    class knob_t *fine_tune_knob;
    class knob_t *glide_rate_knob;
    class knob_t *mw_source_knob;
    class knob_t *mw_destination_knob;
    class knob_t *mw_shaping_knob;
    class knob_t *mw_amount_knob;
    class knob_t *on_source_knob;
    class knob_t *on_destination_knob;
    class knob_t *on_shaping_knob;
    class knob_t *on_amount_knob;
    class knob_t *osc1_octave_knob;
    class knob_t *osc1_wave_knob;
    class knob_t *one_two_sync_knob;
    class knob_t *osc2_freq_normal_knob;
    class knob_t *osc2_freq_sensitive_knob;
    class knob_t *osc2_freq_semitones_knob;
    class knob_t *osc2_octave_knob;
    class knob_t *osc2_wave_knob;
    class knob_t *osc3_freq_normal_knob;
    class knob_t *osc3_freq_sensitive_knob;
    class knob_t *osc3_freq_semitones_knob;
    class knob_t *osc3_octave_knob;
    class knob_t *osc3_wave_knob;
    class knob_t *three_one_fm_knob;
    class knob_t *three_kb_control_knob;
    class knob_t *three_frequency_knob;
    class knob_t *osc1_mix_knob;
    class knob_t *osc1_on_knob;
    class knob_t *osc2_mix_knob;
    class knob_t *osc2_on_knob;
    class knob_t *osc3_mix_knob;
    class knob_t *osc3_on_knob;
    class knob_t *noise_mix_knob;
    class knob_t *noise_on_knob;
    class knob_t *cutoff_knob;
    class knob_t *spacing_knob;
    class knob_t *resonance_knob;
    class knob_t *kb_cont_amount_knob;
    class knob_t *mode_knob;
    class knob_t *filter_attack_knob;
    class knob_t *filter_decay_knob;
    class knob_t *filter_sustain_knob;
    class knob_t *filter_release_knob;
    class knob_t *filter_amount_knob;
    class knob_t *volume_attack_knob;
    class knob_t *volume_decay_knob;
    class knob_t *volume_sustain_knob;
    class knob_t *volume_release_knob;
    class knob_t *master_volume_knob;
    class popup_t *mw_pgm_source_popup;
    class popup_t *mw_pgm_dest_popup;
    class popup_t *mw_pgm_shaping_popup;
    class popup_t *on_pgm_source_popup;
    class popup_t *on_pgm_dest_popup;
    class popup_t *on_pgm_shaping_popup;
    class popup_t *lp_poles_popup;
    class popup_t *hp_poles_popup;
    class popup_t *filter_circuit_popup;
    class popup_t *noise_circuit_popup;
    class popup_t *gate_popup;
    class popup_t *kb_mode_popup;
    class knob_t *osc2_freq_sensitivity_knob;
    class knob_t *osc3_freq_sensitivity_knob;
    class knob_t *release_on_knob;
	// %END_GENERATE%
	char *patchName;
	HMENU hPresetMenu;
	ULONG_PTR gdiplusToken;
	void createControls(void);
	void createToolTip(void);
	void deleteControls(void);
public:
	HWND myWindow;
	HWND hwndTT;
	TOOLINFO toolInfo;
	bool toolTipActive;
	bool patchListActive;
	bool directoryActive;
	int gateLEDValue;
	char curDir[MAX_PATH];
	char curDirFilter[MAX_PATH];
	int numFilesInCurDir;
	int curDirFileIndex;
	char curDirFileData[1024][MAX_PATH];
	HBITMAP panel;
	HBITMAP upArrowButton;
	HBITMAP downArrowButton;
	HBITMAP openPatchButton;
	HBITMAP savePatchButton;
	HBITMAP gateLED;
	int myMouseDownX;
	int myMouseDownY;
	int myMouseHoverX;
	int myMouseHoverY;
	int myMouseMoveX;
	int myMouseMoveY;
	ERect *myRect;  
    AudioEffect* getEffect(void);
    bool getRect (ERect** rect);
    bool open (void* ptr);
    void close(void);
	void menuClicked(int item);
	void leftMouseDown(void);
	void rightMouseDown(void);
	void mouseUp(void);
	void mouseMove(void);
	void popupMIDILearnMenu(void);
	bool controlsAreDirty(void);
	void paintControls(HWND hWnd, HDC memDC, BLENDFUNCTION bf);
	void getToolTipInfo(int *x, int *y, char *text);
	void setParameter(int index, float value);
	void setParameterToEditorFromDSP(int index, float value);
	void setPatchNameToEditorFromDSP(const char *newPatchName);
	const char *getPatchNameToDSPFromEditor(void);
	void setPresetToEditorFromDSP(int preset);
	void overlayPatchDisplay(HDC memDC);
	void hitPatchBrowser(void);
    void setGateLEDToEditorFromDSP(int value);
	bool loadRepatch(const char *path);
	bool saveRepatch(const char *path);
	virtual bool onKeyDown(VstKeyCode& keyCode);
	virtual bool onKeyUp(VstKeyCode& keyCode);
	editor_t(AudioEffect* effect = 0);
	~editor_t();
    float getXScale() {
        float dpiScaleX = 1.0f;
        HDC hdc = GetDC(myWindow);
        dpiScaleX = GetDeviceCaps(hdc, LOGPIXELSX) / 96.0f;
        ReleaseDC(myWindow, hdc);
        return dpiScaleX;
    }
    int getWidth() {
        return (int)(getXScale()*WIDTH);
    }
    float getYScale() {
        float dpiScaleY = 1.0f;
        HDC hdc = GetDC(myWindow);
        dpiScaleY = GetDeviceCaps(hdc, LOGPIXELSY) / 96.0f;
        ReleaseDC(myWindow, hdc);
        return dpiScaleY;
    }
    int getHeight() {
        return (int)(getYScale()*HEIGHT);
    }
};

#endif /* editor_hpp */
