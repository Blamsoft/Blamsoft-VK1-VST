//
//  editor.cpp
//  windowsVST2Instrument
//
//  Created by Andrew John Best on 9/17/17.
//
//

#include <math.h>
#include <windows.h>
#include <CommCtrl.h>
#include <gdiplus.h>
#include <mutex>
#include "..\resource.h"
#include "../../../VST2_SDK/public.sdk/source/vst2.x/audioeffectx.h"
#include "../../../VST2_SDK/public.sdk/source/vst2.x/aeffeditor.h"
#include "knob.h"
#include "popup.h"
#include "editor.h"
#include "bitmap.h"
#include "layout.h"
#include "parameters.h"
#include "vstxsynth.h"
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "msimg32.lib")
#pragma comment(lib, "Comctl32.lib")

extern void *hInstance;

LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	editor_t *editor = (editor_t*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
	switch (message) {
	case WM_ERASEBKGND:
		return TRUE;
	case WM_COMMAND: {
		int item = LOWORD(wParam);
		if (editor->patchListActive) {
			((VstXSynth*)editor->getEffect())->setProgram(item);
			((VstXSynth*)editor->getEffect())->refreshProgram();
			editor->patchListActive = false;
			editor->directoryActive = false;
		}
		else {
			editor->menuClicked(item);
		}
		}
		break;
	case WM_LBUTTONDOWN:
		SetCapture(hWnd);
		editor->myMouseDownX = LOWORD(lParam);
		editor->myMouseDownY = HIWORD(lParam);
		POINT downPoint;
		GetCursorPos(&downPoint);
		editor->myMouseMoveX = downPoint.x;
		editor->myMouseMoveY = downPoint.y;
		editor->hitPatchBrowser();
		editor->leftMouseDown();
		InvalidateRect(hWnd, NULL, true);
		break;
	case WM_LBUTTONUP:
		ReleaseCapture();
		editor->mouseUp();
		InvalidateRect(hWnd, NULL, true);
		break;
	case WM_RBUTTONDOWN:
		editor->myMouseDownX = LOWORD(lParam);
		editor->myMouseDownY = HIWORD(lParam);
		editor->rightMouseDown();
		break;
	case WM_MOUSEMOVE:
		editor->myMouseHoverX = LOWORD(lParam);
		editor->myMouseHoverY = HIWORD(lParam);
		POINT movePoint;
		GetCursorPos(&movePoint);
		editor->myMouseMoveX = movePoint.x;
		editor->myMouseMoveY = movePoint.y;
		editor->mouseMove();
		if (editor->controlsAreDirty()) {
			InvalidateRect(hWnd, NULL, true);
		}
		break;
	case WM_TIMER:
		switch (wParam) {
		case IDT_TIMER_TOOLTIP:
			POINT pt;
			GetCursorPos(&pt);
			if (WindowFromPoint(pt) != hWnd) {
				if (editor->toolTipActive) {
					SendMessage(editor->hwndTT, TTM_TRACKACTIVATE, (WPARAM)FALSE, (LPARAM)&editor->toolInfo);
					editor->toolTipActive = false;
				}
				break;
			}
			int x = 0;
			int y = 0;
			char text[80];
			sprintf(text, "Error");
			editor->getToolTipInfo(&x, &y, text);
			if (x == 0 && y == 0) {
				if (editor->toolTipActive) {
					SendMessage(editor->hwndTT, TTM_TRACKACTIVATE, (WPARAM)FALSE, (LPARAM)&editor->toolInfo);
					editor->toolTipActive = false;
				}
			}
			else {
				POINT pt;
				pt.x = x;
				pt.y = y;
				ClientToScreen(hWnd, &pt);
				editor->toolInfo.lpszText = text;
				SendMessage(editor->hwndTT, TTM_UPDATETIPTEXT, 0, (LPARAM)(LPTOOLINFO)&editor->toolInfo);
				SendMessage(editor->hwndTT, TTM_TRACKPOSITION, 0, (LPARAM)MAKELPARAM(pt.x, pt.y));
				if (!editor->toolTipActive) {
					SendMessage(editor->hwndTT, TTM_TRACKACTIVATE, (WPARAM)TRUE, (LPARAM)&editor->toolInfo);
					editor->toolTipActive = true;
				}
			}
		}
		break;
	case WM_PAINT: {
		PAINTSTRUCT  ps;
		HDC hDC = BeginPaint(hWnd, &ps);
		HDC memDC = CreateCompatibleDC(hDC);

		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.SourceConstantAlpha = 0xff;
		bf.AlphaFormat = AC_SRC_ALPHA;

		HBITMAP hBitmap = CreateCompatibleBitmap(hDC, editor->getWidth(), editor->getHeight());
		HANDLE handle = SelectObject(memDC, hBitmap);

		overlayImage(hWnd, memDC, bf, editor->panel, 0, 0, editor->getWidth(), editor->getHeight(), 0);
		overlayImage(hWnd, memDC, bf, editor->upArrowButton, UP_ARROW_X_EDITOR, UP_ARROW_Y_EDITOR, UP_ARROW_W_EDITOR, UP_ARROW_H_EDITOR, 0);
		overlayImage(hWnd, memDC, bf, editor->downArrowButton, DOWN_ARROW_X_EDITOR, DOWN_ARROW_Y_EDITOR, DOWN_ARROW_W_EDITOR, DOWN_ARROW_H_EDITOR, 0);
		overlayImage(hWnd, memDC, bf, editor->openPatchButton, OPEN_PATCH_X_EDITOR, OPEN_PATCH_Y_EDITOR, OPEN_PATCH_W_EDITOR, OPEN_PATCH_H_EDITOR, 0);
		overlayImage(hWnd, memDC, bf, editor->savePatchButton, SAVE_PATCH_X_EDITOR, SAVE_PATCH_Y_EDITOR, SAVE_PATCH_W_EDITOR, SAVE_PATCH_H_EDITOR, 0);
		editor->overlayPatchDisplay(memDC);
		if (editor->gateLEDValue > 0) {
			overlayImage(hWnd, memDC, bf, editor->gateLED, GATE_LED_X_EDITOR, GATE_LED_Y_EDITOR, GATE_LED_W_EDITOR, GATE_LED_H_EDITOR, 0);
		}

		editor->paintControls(hWnd, memDC, bf);

		BitBlt(hDC, 0, 0, editor->getWidth(), editor->getHeight(), memDC, 0, 0, SRCCOPY);
		SelectObject(memDC, handle);

		DeleteObject(hBitmap);
		DeleteDC(memDC);
		ReleaseDC(hWnd, hDC);
		ValidateRect(hWnd, NULL);
		break;
		}
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

bool editor_t::onKeyDown(VstKeyCode& keyCode) {
	if (keyCode.virt == VKEY_UP || keyCode.virt == VKEY_DOWN) {
		myMouseDownX = 0;
		myMouseDownY = 0;
		hitPatchBrowser();
		return true;
	}
	return false;
}

bool editor_t::onKeyUp(VstKeyCode& keyCode) {
	return false;
}

editor_t *openSaveEditor;

UINT_PTR CALLBACK LoadOFNHookProc(HWND hDlg, UINT uiMsg, WPARAM wParam, LPARAM lParam)
{
	HWND hParent = GetParent(hDlg);
	editor_t *editor = openSaveEditor;
	if (uiMsg == WM_INITDIALOG) {
		POINT pt;
		pt.x = editor->myMouseDownX;
		pt.y = editor->myMouseDownY;
		ClientToScreen(editor->myWindow, &pt);
		SetWindowPos(hParent, 0, pt.x-200, pt.y-100, 0, 0, SWP_NOSIZE);
	}
	else if (uiMsg == WM_NOTIFY) {
		OFNOTIFY *pOfn = (OFNOTIFY*)lParam;
		if (pOfn->hdr.code == CDN_SELCHANGE) {
			OPENFILENAME* pOpfn = pOfn->lpOFN;
			char path[MAX_PATH];
			SendMessage(hParent, CDM_GETFILEPATH, (WPARAM)MAX_PATH, (LPARAM)path);
			char drive[64];
			char ext[64];
			char folder[MAX_PATH];
			char fname[MAX_PATH];
			_splitpath(path, drive, folder, fname, ext);
			if (strcmp(ext, ".repatch") == 0) {
				// save current patch
				void *data = NULL;
				VstInt32 size = ((VstXSynth*)editor->getEffect())->getChunk(&data, false);
				void *chunk = malloc(size);
				memcpy(chunk, data, size);
				// load patch
				bool success = editor->loadRepatch(path);
				if (success) {
					editor->setPatchNameToEditorFromDSP(fname);

					editor->directoryActive = true;
					strcpy(editor->curDir, drive);
					strcat(editor->curDir, folder);
					strcpy(editor->curDirFilter, editor->curDir);
					strcat(editor->curDirFilter, "*.repatch");

					WIN32_FIND_DATA findFileData;
					HANDLE hFind;
					hFind = FindFirstFile(editor->curDirFilter, &findFileData);
					if (hFind != INVALID_HANDLE_VALUE) {
						int i = 0;
						do {
							char filePath[MAX_PATH];
							strcpy(filePath, editor->curDir);
							strcat(filePath, findFileData.cFileName);
							strcpy(editor->curDirFileData[i], filePath);
							char dirFname[MAX_PATH];
							_splitpath(filePath, NULL, NULL, dirFname, NULL);
							if (strcmp(fname, dirFname) == 0) {
								editor->curDirFileIndex = i;
							}
							i++;
						} while (FindNextFile(hFind, &findFileData));
						editor->numFilesInCurDir = i;
						FindClose(hFind);
					}
				}
				else {
					// restore current patch
					((VstXSynth*)editor->getEffect())->setChunk(chunk, size, false);
					MessageBox(NULL, "Error: Could not load patch file :-(", "Load Patch", MB_OK);
				}
				free(chunk);
			}
		}
	}
	return 0;
}

UINT_PTR CALLBACK SaveOFNHookProc(HWND hDlg, UINT uiMsg, WPARAM wParam, LPARAM lParam)
{
	HWND hParent = GetParent(hDlg);
	editor_t *editor = openSaveEditor;
	if (uiMsg == WM_INITDIALOG) {
		POINT pt;
		pt.x = editor->myMouseDownX;
		pt.y = editor->myMouseDownY;
		ClientToScreen(editor->myWindow, &pt);
		SetWindowPos(hParent, 0, pt.x - 220, pt.y - 100, 0, 0, SWP_NOSIZE);
	}
	return 0;
}

void editor_t::popupMIDILearnMenu(void) {
	HMENU hMIDILearnMenu = CreatePopupMenu();
	InsertMenu(hMIDILearnMenu, 0, MF_BYPOSITION | MF_STRING, 0, "MIDI Learn");
	InsertMenu(hMIDILearnMenu, 1, MF_BYPOSITION | MF_STRING, 1, "MIDI Forget");
	SetForegroundWindow(myWindow);
	POINT pt;
	pt.x = myMouseDownX;
	pt.y = myMouseDownY;
	ClientToScreen(myWindow, &pt);
	TrackPopupMenu(hMIDILearnMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, myWindow, NULL);
}

extern const int kNumPrograms;

void editor_t::hitPatchBrowser(void) {
	bool upArrowHit = false;
	if (myMouseDownX > UP_ARROW_X_SCALED && myMouseDownX < UP_ARROW_X_SCALED + UP_ARROW_W_SCALED) {
		if (myMouseDownY > UP_ARROW_Y_SCALED && myMouseDownY < UP_ARROW_Y_SCALED + UP_ARROW_H_SCALED) {
			upArrowHit = true;
		}
	}
	if (GetKeyState(VK_UP) < 0) {
		upArrowHit = true;
	}
	if (upArrowHit) {
		if (directoryActive) {
			curDirFileIndex--;
			if (curDirFileIndex < 0) {
				curDirFileIndex += numFilesInCurDir;
			}
			loadRepatch(curDirFileData[curDirFileIndex]);
			char fname[MAX_PATH];
			_splitpath(curDirFileData[curDirFileIndex], NULL, NULL, fname, NULL);
			setPatchNameToEditorFromDSP(fname);
		}
		else {
			int curProgram = ((VstXSynth*)effect)->getProgram();
			curProgram--;
			if (curProgram < 0) {
				curProgram += kNumPrograms;
			}
			((VstXSynth*)effect)->setProgram(curProgram);
		}
	}
	bool downArrowHit = false;
	if (myMouseDownX > DOWN_ARROW_X_SCALED && myMouseDownX < DOWN_ARROW_X_SCALED + DOWN_ARROW_W_SCALED) {
		if (myMouseDownY > DOWN_ARROW_Y_SCALED && myMouseDownY < DOWN_ARROW_Y_SCALED + DOWN_ARROW_H_SCALED) {
			downArrowHit = true;
		}
	}
	if (GetKeyState(VK_DOWN) < 0) {
		downArrowHit = true;
	}
	if (downArrowHit) {
		if (directoryActive) {
			curDirFileIndex++;
			curDirFileIndex %= numFilesInCurDir;
			loadRepatch(curDirFileData[curDirFileIndex]);
			char fname[MAX_PATH];
			_splitpath(curDirFileData[curDirFileIndex], NULL, NULL, fname, NULL);
			setPatchNameToEditorFromDSP(fname);
		}
		else {
			int curProgram = ((VstXSynth*)effect)->getProgram();
			curProgram++;
			curProgram %= kNumPrograms;
			((VstXSynth*)effect)->setProgram(curProgram);
		}
	}
	bool listHit = false;
	if (myMouseDownX > PATCH_DISPLAY_X_SCALED && myMouseDownX < PATCH_DISPLAY_X_SCALED + PATCH_DISPLAY_W_SCALED) {
		if (myMouseDownY > PATCH_DISPLAY_Y_SCALED && myMouseDownY < PATCH_DISPLAY_Y_SCALED + PATCH_DISPLAY_H_SCALED) {
			listHit = true;
		}
	}
	if (listHit) {
		if (patchListActive) {
			DestroyMenu(hPresetMenu);
			patchListActive = false;
			return;
		}
		patchListActive = true;
		// %GENERATE_PRESETS%
        // Preset Menu
        hPresetMenu = CreatePopupMenu();
        InsertMenu(hPresetMenu, 0, MF_BYPOSITION | MF_STRING, 0, "Default");
        HMENU BassSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)BassSubMenu, "Bass");
        InsertMenu(BassSubMenu, 1, MF_BYPOSITION | MF_STRING, 1, "80s Bass");
        InsertMenu(BassSubMenu, 2, MF_BYPOSITION | MF_STRING, 2, "Accelerator");
        InsertMenu(BassSubMenu, 3, MF_BYPOSITION | MF_STRING, 3, "Bassic");
        InsertMenu(BassSubMenu, 4, MF_BYPOSITION | MF_STRING, 4, "Big Bottom");
        InsertMenu(BassSubMenu, 5, MF_BYPOSITION | MF_STRING, 5, "Bombasstic");
        InsertMenu(BassSubMenu, 6, MF_BYPOSITION | MF_STRING, 6, "Bright Bass");
        InsertMenu(BassSubMenu, 7, MF_BYPOSITION | MF_STRING, 7, "Classic Talking");
        InsertMenu(BassSubMenu, 8, MF_BYPOSITION | MF_STRING, 8, "Destructoid");
        InsertMenu(BassSubMenu, 9, MF_BYPOSITION | MF_STRING, 9, "Detuned Double");
        InsertMenu(BassSubMenu, 10, MF_BYPOSITION | MF_STRING, 10, "Dirty Bass");
        InsertMenu(BassSubMenu, 11, MF_BYPOSITION | MF_STRING, 11, "Double Decker");
        InsertMenu(BassSubMenu, 12, MF_BYPOSITION | MF_STRING, 12, "Fisticuffs");
        InsertMenu(BassSubMenu, 13, MF_BYPOSITION | MF_STRING, 13, "Funky Rez");
        InsertMenu(BassSubMenu, 14, MF_BYPOSITION | MF_STRING, 14, "Gut Punch");
        InsertMenu(BassSubMenu, 15, MF_BYPOSITION | MF_STRING, 15, "Hi Rez");
        InsertMenu(BassSubMenu, 16, MF_BYPOSITION | MF_STRING, 16, "Hollow Bass");
        InsertMenu(BassSubMenu, 17, MF_BYPOSITION | MF_STRING, 17, "Keeper");
        InsertMenu(BassSubMenu, 18, MF_BYPOSITION | MF_STRING, 18, "Lo Rez");
        InsertMenu(BassSubMenu, 19, MF_BYPOSITION | MF_STRING, 19, "Low Pro");
        InsertMenu(BassSubMenu, 20, MF_BYPOSITION | MF_STRING, 20, "Nice One");
        InsertMenu(BassSubMenu, 21, MF_BYPOSITION | MF_STRING, 21, "Night Drive");
        InsertMenu(BassSubMenu, 22, MF_BYPOSITION | MF_STRING, 22, "Nostalgia");
        InsertMenu(BassSubMenu, 23, MF_BYPOSITION | MF_STRING, 23, "Perky");
        InsertMenu(BassSubMenu, 24, MF_BYPOSITION | MF_STRING, 24, "Space Base");
        InsertMenu(BassSubMenu, 25, MF_BYPOSITION | MF_STRING, 25, "Stereo Bass");
        InsertMenu(BassSubMenu, 26, MF_BYPOSITION | MF_STRING, 26, "Tardis Time");
        InsertMenu(BassSubMenu, 27, MF_BYPOSITION | MF_STRING, 27, "Ultrathin");
        InsertMenu(BassSubMenu, 28, MF_BYPOSITION | MF_STRING, 28, "Upright");
        HMENU BrightLeadSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)BrightLeadSubMenu, "Bright Lead");
        InsertMenu(BrightLeadSubMenu, 1, MF_BYPOSITION | MF_STRING, 29, "Big Muff");
        InsertMenu(BrightLeadSubMenu, 2, MF_BYPOSITION | MF_STRING, 30, "Blamsaw");
        InsertMenu(BrightLeadSubMenu, 3, MF_BYPOSITION | MF_STRING, 31, "Bowed Saw");
        InsertMenu(BrightLeadSubMenu, 4, MF_BYPOSITION | MF_STRING, 32, "Broken Trim Pot");
        InsertMenu(BrightLeadSubMenu, 5, MF_BYPOSITION | MF_STRING, 33, "Busy Monday");
        InsertMenu(BrightLeadSubMenu, 6, MF_BYPOSITION | MF_STRING, 34, "Classic Rock");
        InsertMenu(BrightLeadSubMenu, 7, MF_BYPOSITION | MF_STRING, 35, "Cubic Power");
        InsertMenu(BrightLeadSubMenu, 8, MF_BYPOSITION | MF_STRING, 36, "ELP vs ELO");
        InsertMenu(BrightLeadSubMenu, 9, MF_BYPOSITION | MF_STRING, 37, "Envelope Check");
        InsertMenu(BrightLeadSubMenu, 10, MF_BYPOSITION | MF_STRING, 38, "Evolution");
        InsertMenu(BrightLeadSubMenu, 11, MF_BYPOSITION | MF_STRING, 39, "Faceball 2000");
        InsertMenu(BrightLeadSubMenu, 12, MF_BYPOSITION | MF_STRING, 40, "Freezer Burn");
        InsertMenu(BrightLeadSubMenu, 13, MF_BYPOSITION | MF_STRING, 41, "Manheim Christmas");
        InsertMenu(BrightLeadSubMenu, 14, MF_BYPOSITION | MF_STRING, 42, "Master Switch");
        InsertMenu(BrightLeadSubMenu, 15, MF_BYPOSITION | MF_STRING, 43, "Mild FM");
        InsertMenu(BrightLeadSubMenu, 16, MF_BYPOSITION | MF_STRING, 44, "Modern Jazz");
        InsertMenu(BrightLeadSubMenu, 17, MF_BYPOSITION | MF_STRING, 45, "Noise to Signal");
        InsertMenu(BrightLeadSubMenu, 18, MF_BYPOSITION | MF_STRING, 46, "Octavized");
        InsertMenu(BrightLeadSubMenu, 19, MF_BYPOSITION | MF_STRING, 47, "Old School");
        InsertMenu(BrightLeadSubMenu, 20, MF_BYPOSITION | MF_STRING, 48, "Patch Chord");
        InsertMenu(BrightLeadSubMenu, 21, MF_BYPOSITION | MF_STRING, 49, "Prog Piano");
        InsertMenu(BrightLeadSubMenu, 22, MF_BYPOSITION | MF_STRING, 50, "Resonant Fourths");
        InsertMenu(BrightLeadSubMenu, 23, MF_BYPOSITION | MF_STRING, 51, "Rhythmic Filter");
        InsertMenu(BrightLeadSubMenu, 24, MF_BYPOSITION | MF_STRING, 52, "Rhythmic Wave");
        InsertMenu(BrightLeadSubMenu, 25, MF_BYPOSITION | MF_STRING, 53, "Rock Opera");
        InsertMenu(BrightLeadSubMenu, 26, MF_BYPOSITION | MF_STRING, 54, "Shake n Bake");
        InsertMenu(BrightLeadSubMenu, 27, MF_BYPOSITION | MF_STRING, 55, "Snarky");
        InsertMenu(BrightLeadSubMenu, 28, MF_BYPOSITION | MF_STRING, 56, "Space Lead");
        InsertMenu(BrightLeadSubMenu, 29, MF_BYPOSITION | MF_STRING, 57, "Squelch");
        InsertMenu(BrightLeadSubMenu, 30, MF_BYPOSITION | MF_STRING, 58, "Super Saw");
        InsertMenu(BrightLeadSubMenu, 31, MF_BYPOSITION | MF_STRING, 59, "Sync Summoned");
        InsertMenu(BrightLeadSubMenu, 32, MF_BYPOSITION | MF_STRING, 60, "Take Five");
        InsertMenu(BrightLeadSubMenu, 33, MF_BYPOSITION | MF_STRING, 61, "Three Square");
        InsertMenu(BrightLeadSubMenu, 34, MF_BYPOSITION | MF_STRING, 62, "Trombone");
        InsertMenu(BrightLeadSubMenu, 35, MF_BYPOSITION | MF_STRING, 63, "Ultralight");
        InsertMenu(BrightLeadSubMenu, 36, MF_BYPOSITION | MF_STRING, 64, "Wave Shaper");
        InsertMenu(BrightLeadSubMenu, 37, MF_BYPOSITION | MF_STRING, 65, "Whiz Kid");
        InsertMenu(BrightLeadSubMenu, 38, MF_BYPOSITION | MF_STRING, 66, "Wide Open");
        HMENU ElectroBassbyeXodeSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)ElectroBassbyeXodeSubMenu, "Electro Bass by eXode");
        InsertMenu(ElectroBassbyeXodeSubMenu, 1, MF_BYPOSITION | MF_STRING, 67, "Americano EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 2, MF_BYPOSITION | MF_STRING, 68, "Armadillo EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 3, MF_BYPOSITION | MF_STRING, 69, "Attitude Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 4, MF_BYPOSITION | MF_STRING, 70, "Baking Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 5, MF_BYPOSITION | MF_STRING, 71, "Barber Pole EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 6, MF_BYPOSITION | MF_STRING, 72, "Big Boss EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 7, MF_BYPOSITION | MF_STRING, 73, "Bigger Badder EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 8, MF_BYPOSITION | MF_STRING, 74, "Bossy Major EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 9, MF_BYPOSITION | MF_STRING, 75, "Butter Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 10, MF_BYPOSITION | MF_STRING, 76, "CMOS EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 11, MF_BYPOSITION | MF_STRING, 77, "Chipper EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 12, MF_BYPOSITION | MF_STRING, 78, "Classic Rez EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 13, MF_BYPOSITION | MF_STRING, 79, "Cruel Squarer EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 14, MF_BYPOSITION | MF_STRING, 80, "Damped Square EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 15, MF_BYPOSITION | MF_STRING, 81, "Data Packet EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 16, MF_BYPOSITION | MF_STRING, 82, "Detroit Minor EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 17, MF_BYPOSITION | MF_STRING, 83, "Dial In EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 18, MF_BYPOSITION | MF_STRING, 84, "Don't Tell EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 19, MF_BYPOSITION | MF_STRING, 85, "Electro Saw EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 20, MF_BYPOSITION | MF_STRING, 86, "Error Code EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 21, MF_BYPOSITION | MF_STRING, 87, "Funkd Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 22, MF_BYPOSITION | MF_STRING, 88, "Ghastly Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 23, MF_BYPOSITION | MF_STRING, 89, "Go Fourth EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 24, MF_BYPOSITION | MF_STRING, 90, "Hauser EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 25, MF_BYPOSITION | MF_STRING, 91, "Imagine EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 26, MF_BYPOSITION | MF_STRING, 92, "Keen Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 27, MF_BYPOSITION | MF_STRING, 93, "Lectro EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 28, MF_BYPOSITION | MF_STRING, 94, "Lush Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 29, MF_BYPOSITION | MF_STRING, 95, "Mellow Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 30, MF_BYPOSITION | MF_STRING, 96, "Meta Square EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 31, MF_BYPOSITION | MF_STRING, 97, "Moto Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 32, MF_BYPOSITION | MF_STRING, 98, "New School EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 33, MF_BYPOSITION | MF_STRING, 99, "Nightmare EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 34, MF_BYPOSITION | MF_STRING, 100, "POW Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 35, MF_BYPOSITION | MF_STRING, 101, "Quacker EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 36, MF_BYPOSITION | MF_STRING, 102, "Rubbery EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 37, MF_BYPOSITION | MF_STRING, 103, "Saw Alert EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 38, MF_BYPOSITION | MF_STRING, 104, "Sawy Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 39, MF_BYPOSITION | MF_STRING, 105, "Squaring Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 40, MF_BYPOSITION | MF_STRING, 106, "Stringent EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 41, MF_BYPOSITION | MF_STRING, 107, "Talker EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 42, MF_BYPOSITION | MF_STRING, 108, "The Foundation EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 43, MF_BYPOSITION | MF_STRING, 109, "Toadstool EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 44, MF_BYPOSITION | MF_STRING, 110, "Tom Cat EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 45, MF_BYPOSITION | MF_STRING, 111, "Trinity EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 46, MF_BYPOSITION | MF_STRING, 112, "Ultran EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 47, MF_BYPOSITION | MF_STRING, 113, "Upset Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 48, MF_BYPOSITION | MF_STRING, 114, "What If EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 49, MF_BYPOSITION | MF_STRING, 115, "Wub Wub Bass EX");
        InsertMenu(ElectroBassbyeXodeSubMenu, 50, MF_BYPOSITION | MF_STRING, 116, "Yet Another House EX");
        HMENU FXSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)FXSubMenu, "FX");
        InsertMenu(FXSubMenu, 1, MF_BYPOSITION | MF_STRING, 117, "Blast");
        InsertMenu(FXSubMenu, 2, MF_BYPOSITION | MF_STRING, 118, "Broken Drum");
        InsertMenu(FXSubMenu, 3, MF_BYPOSITION | MF_STRING, 119, "Broken Gong");
        InsertMenu(FXSubMenu, 4, MF_BYPOSITION | MF_STRING, 120, "Documentary");
        InsertMenu(FXSubMenu, 5, MF_BYPOSITION | MF_STRING, 121, "Droplets");
        InsertMenu(FXSubMenu, 6, MF_BYPOSITION | MF_STRING, 122, "FM Fade");
        InsertMenu(FXSubMenu, 7, MF_BYPOSITION | MF_STRING, 123, "FM Rez");
        InsertMenu(FXSubMenu, 8, MF_BYPOSITION | MF_STRING, 124, "Filter Noise");
        InsertMenu(FXSubMenu, 9, MF_BYPOSITION | MF_STRING, 125, "Future Jazz");
        InsertMenu(FXSubMenu, 10, MF_BYPOSITION | MF_STRING, 126, "Hammer Time");
        InsertMenu(FXSubMenu, 11, MF_BYPOSITION | MF_STRING, 127, "Kick");
        InsertMenu(FXSubMenu, 12, MF_BYPOSITION | MF_STRING, 128, "Knocker");
        InsertMenu(FXSubMenu, 13, MF_BYPOSITION | MF_STRING, 129, "Rhythmic Chord");
        InsertMenu(FXSubMenu, 14, MF_BYPOSITION | MF_STRING, 130, "Slow Fade");
        InsertMenu(FXSubMenu, 15, MF_BYPOSITION | MF_STRING, 131, "Slowly Dying");
        InsertMenu(FXSubMenu, 16, MF_BYPOSITION | MF_STRING, 132, "THX 1337");
        InsertMenu(FXSubMenu, 17, MF_BYPOSITION | MF_STRING, 133, "Wave");
        HMENU PercLeadSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)PercLeadSubMenu, "Perc Lead");
        InsertMenu(PercLeadSubMenu, 1, MF_BYPOSITION | MF_STRING, 134, "80s Hit");
        InsertMenu(PercLeadSubMenu, 2, MF_BYPOSITION | MF_STRING, 135, "B4");
        InsertMenu(PercLeadSubMenu, 3, MF_BYPOSITION | MF_STRING, 136, "Cheeseball");
        InsertMenu(PercLeadSubMenu, 4, MF_BYPOSITION | MF_STRING, 137, "Cubic Rez");
        InsertMenu(PercLeadSubMenu, 5, MF_BYPOSITION | MF_STRING, 138, "Monoclav");
        InsertMenu(PercLeadSubMenu, 6, MF_BYPOSITION | MF_STRING, 139, "Neon");
        InsertMenu(PercLeadSubMenu, 7, MF_BYPOSITION | MF_STRING, 140, "Nosey");
        InsertMenu(PercLeadSubMenu, 8, MF_BYPOSITION | MF_STRING, 141, "Original Hip");
        InsertMenu(PercLeadSubMenu, 9, MF_BYPOSITION | MF_STRING, 142, "Panning Bells");
        InsertMenu(PercLeadSubMenu, 10, MF_BYPOSITION | MF_STRING, 143, "Pizzacato");
        InsertMenu(PercLeadSubMenu, 11, MF_BYPOSITION | MF_STRING, 144, "Plucked Glass");
        InsertMenu(PercLeadSubMenu, 12, MF_BYPOSITION | MF_STRING, 145, "Plucked Triangles");
        InsertMenu(PercLeadSubMenu, 13, MF_BYPOSITION | MF_STRING, 146, "Redonkulous Rez");
        InsertMenu(PercLeadSubMenu, 14, MF_BYPOSITION | MF_STRING, 147, "Rez Attack");
        InsertMenu(PercLeadSubMenu, 15, MF_BYPOSITION | MF_STRING, 148, "Slow Filter");
        InsertMenu(PercLeadSubMenu, 16, MF_BYPOSITION | MF_STRING, 149, "Stop Watch");
        InsertMenu(PercLeadSubMenu, 17, MF_BYPOSITION | MF_STRING, 150, "Thumb Piano");
        InsertMenu(PercLeadSubMenu, 18, MF_BYPOSITION | MF_STRING, 151, "Velocity Rez");
        HMENU SoftLeadSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)SoftLeadSubMenu, "Soft Lead");
        InsertMenu(SoftLeadSubMenu, 1, MF_BYPOSITION | MF_STRING, 152, "Acid Jazz");
        InsertMenu(SoftLeadSubMenu, 2, MF_BYPOSITION | MF_STRING, 153, "Chick Filet");
        InsertMenu(SoftLeadSubMenu, 3, MF_BYPOSITION | MF_STRING, 154, "Detune Sweep");
        InsertMenu(SoftLeadSubMenu, 4, MF_BYPOSITION | MF_STRING, 155, "Educational TV");
        InsertMenu(SoftLeadSubMenu, 5, MF_BYPOSITION | MF_STRING, 156, "Either");
        InsertMenu(SoftLeadSubMenu, 6, MF_BYPOSITION | MF_STRING, 157, "English Horn");
        InsertMenu(SoftLeadSubMenu, 7, MF_BYPOSITION | MF_STRING, 158, "Half The Man");
        InsertMenu(SoftLeadSubMenu, 8, MF_BYPOSITION | MF_STRING, 159, "High Fives");
        InsertMenu(SoftLeadSubMenu, 9, MF_BYPOSITION | MF_STRING, 160, "High Fours");
        InsertMenu(SoftLeadSubMenu, 10, MF_BYPOSITION | MF_STRING, 161, "Lazy Sunday");
        InsertMenu(SoftLeadSubMenu, 11, MF_BYPOSITION | MF_STRING, 162, "Mellow Jello");
        InsertMenu(SoftLeadSubMenu, 12, MF_BYPOSITION | MF_STRING, 163, "Silky");
        InsertMenu(SoftLeadSubMenu, 13, MF_BYPOSITION | MF_STRING, 164, "Simple Sync");
        InsertMenu(SoftLeadSubMenu, 14, MF_BYPOSITION | MF_STRING, 165, "Singing Mod Wheel");
        InsertMenu(SoftLeadSubMenu, 15, MF_BYPOSITION | MF_STRING, 166, "Single Serving");
        InsertMenu(SoftLeadSubMenu, 16, MF_BYPOSITION | MF_STRING, 167, "Skinny");
        InsertMenu(SoftLeadSubMenu, 17, MF_BYPOSITION | MF_STRING, 168, "Slow Saw");
        InsertMenu(SoftLeadSubMenu, 18, MF_BYPOSITION | MF_STRING, 169, "Smooth Glide");
        InsertMenu(SoftLeadSubMenu, 19, MF_BYPOSITION | MF_STRING, 170, "Switched On");
        InsertMenu(SoftLeadSubMenu, 20, MF_BYPOSITION | MF_STRING, 171, "Sync Rez");
        InsertMenu(SoftLeadSubMenu, 21, MF_BYPOSITION | MF_STRING, 172, "Touch Tone");
        InsertMenu(SoftLeadSubMenu, 22, MF_BYPOSITION | MF_STRING, 173, "Tri Tone");
        InsertMenu(SoftLeadSubMenu, 23, MF_BYPOSITION | MF_STRING, 174, "Triangular");
        InsertMenu(SoftLeadSubMenu, 24, MF_BYPOSITION | MF_STRING, 175, "Tricky");
        InsertMenu(SoftLeadSubMenu, 25, MF_BYPOSITION | MF_STRING, 176, "Ultrasmooth");
        InsertMenu(SoftLeadSubMenu, 26, MF_BYPOSITION | MF_STRING, 177, "Vibrato Thirds");
        InsertMenu(SoftLeadSubMenu, 27, MF_BYPOSITION | MF_STRING, 178, "Wind Tunnel");
        HMENU SynthwavebyeXodeSubMenu = CreatePopupMenu();
        AppendMenu(hPresetMenu, MF_POPUP, (UINT_PTR)SynthwavebyeXodeSubMenu, "Synthwave by eXode");
        InsertMenu(SynthwavebyeXodeSubMenu, 1, MF_BYPOSITION | MF_STRING, 179, "BA Carpenter EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 2, MF_BYPOSITION | MF_STRING, 180, "BA Dark Sustain EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 3, MF_BYPOSITION | MF_STRING, 181, "BA Deep Stab EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 4, MF_BYPOSITION | MF_STRING, 182, "BA Division EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 5, MF_BYPOSITION | MF_STRING, 183, "BA Founders EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 6, MF_BYPOSITION | MF_STRING, 184, "BA Hard EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 7, MF_BYPOSITION | MF_STRING, 185, "BA Harsh EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 8, MF_BYPOSITION | MF_STRING, 186, "BA Heth Saley EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 9, MF_BYPOSITION | MF_STRING, 187, "BA New Retro EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 10, MF_BYPOSITION | MF_STRING, 188, "BA Overdriven EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 11, MF_BYPOSITION | MF_STRING, 189, "BA Prodigal EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 12, MF_BYPOSITION | MF_STRING, 190, "BA Puncher EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 13, MF_BYPOSITION | MF_STRING, 191, "BA Reso EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 14, MF_BYPOSITION | MF_STRING, 192, "BA Rogue Sync EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 15, MF_BYPOSITION | MF_STRING, 193, "BA Space Cowboy EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 16, MF_BYPOSITION | MF_STRING, 194, "BA Staccato EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 17, MF_BYPOSITION | MF_STRING, 195, "BA Sweep EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 18, MF_BYPOSITION | MF_STRING, 196, "BA Three Saws EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 19, MF_BYPOSITION | MF_STRING, 197, "BA Tough EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 20, MF_BYPOSITION | MF_STRING, 198, "BA Turbo Star EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 21, MF_BYPOSITION | MF_STRING, 199, "LD Ancient Relic EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 22, MF_BYPOSITION | MF_STRING, 200, "LD Blade Brass EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 23, MF_BYPOSITION | MF_STRING, 201, "LD Chip Tune EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 24, MF_BYPOSITION | MF_STRING, 202, "LD Elegant EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 25, MF_BYPOSITION | MF_STRING, 203, "LD Fifth Element EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 26, MF_BYPOSITION | MF_STRING, 204, "LD Hard Sync EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 27, MF_BYPOSITION | MF_STRING, 205, "LD Octave Saws EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 28, MF_BYPOSITION | MF_STRING, 206, "LD Odyssey EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 29, MF_BYPOSITION | MF_STRING, 207, "LD Poodles EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 30, MF_BYPOSITION | MF_STRING, 208, "LD Progressive EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 31, MF_BYPOSITION | MF_STRING, 209, "LD Pulse Width EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 32, MF_BYPOSITION | MF_STRING, 210, "LD Source EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 33, MF_BYPOSITION | MF_STRING, 211, "LD Splash Wave EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 34, MF_BYPOSITION | MF_STRING, 212, "LD Tape Lead EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 35, MF_BYPOSITION | MF_STRING, 213, "LD Unstable EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 36, MF_BYPOSITION | MF_STRING, 214, "SY Berlin School EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 37, MF_BYPOSITION | MF_STRING, 215, "SY Crystal EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 38, MF_BYPOSITION | MF_STRING, 216, "SY Gentle Night EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 39, MF_BYPOSITION | MF_STRING, 217, "SY High Life EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 40, MF_BYPOSITION | MF_STRING, 218, "SY New Retro Wave EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 41, MF_BYPOSITION | MF_STRING, 219, "SY Noise Fall EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 42, MF_BYPOSITION | MF_STRING, 220, "SY Noise Rise EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 43, MF_BYPOSITION | MF_STRING, 221, "SY Overtone EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 44, MF_BYPOSITION | MF_STRING, 222, "SY Resonating EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 45, MF_BYPOSITION | MF_STRING, 223, "SY Ricochet EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 46, MF_BYPOSITION | MF_STRING, 224, "SY Savvy EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 47, MF_BYPOSITION | MF_STRING, 225, "SY Sid Trill EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 48, MF_BYPOSITION | MF_STRING, 226, "SY Simple Saw EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 49, MF_BYPOSITION | MF_STRING, 227, "SY Synthwave EX");
        InsertMenu(SynthwavebyeXodeSubMenu, 50, MF_BYPOSITION | MF_STRING, 228, "SY Thin Picker EX");
		// %END_GENERATE_PRESETS%

		SetForegroundWindow(myWindow);
		POINT pt;
		pt.x = myMouseDownX;
		pt.y = myMouseDownY;
		ClientToScreen(myWindow, &pt);
		TrackPopupMenu(hPresetMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, myWindow, NULL);
	}
	else {
		patchListActive = false;
	}
	bool openHit = false;
	if (myMouseDownX > OPEN_PATCH_X_SCALED && myMouseDownX < OPEN_PATCH_X_SCALED + OPEN_PATCH_W_SCALED) {
		if (myMouseDownY > OPEN_PATCH_Y_SCALED && myMouseDownY < OPEN_PATCH_Y_SCALED + OPEN_PATCH_H_SCALED) {
			openHit = true;
		}
	}
	if (openHit) {
		// Open file
		char szFile[1024];
		OPENFILENAME ofn;
		ZeroMemory(&ofn, sizeof(ofn));
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = NULL;
		ofn.lpstrFile = szFile;
		ofn.lpstrFile[0] = '\0';
		ofn.nMaxFile = sizeof(szFile);
		ofn.lpstrFilter = "Repatch\0*.repatch\0";
		ofn.nFilterIndex = 1;
		ofn.lpstrFileTitle = NULL;
		ofn.nMaxFileTitle = 0;
		ofn.lpstrInitialDir = NULL;
		ofn.lpfnHook = LoadOFNHookProc;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_ENABLEHOOK;
		// save current patch
		void *data = NULL;
		VstInt32 size = ((VstXSynth*)effect)->getChunk(&data, false);
		void *chunk = malloc(size);
		memcpy(chunk, data, size);
		bool savedDirectoryActive = directoryActive;
		openSaveEditor = this;
		GetOpenFileName(&ofn);
		if (ofn.lpstrFile[0] == '\0') {
			// restore current patch
			((VstXSynth*)effect)->setChunk(chunk, size, false);
			directoryActive = savedDirectoryActive;
		}
		free(chunk);
		/*
		if (ofn.lpstrFile[0] != '\0') {
			char fname[MAX_PATH];
			char ext[64];
			_splitpath(ofn.lpstrFile, NULL, NULL, fname, ext);
			if (strcmp(ext, ".repatch") == 0) {
				setPatchNameToEditorFromDSP(fname);
				bool success = loadRepatch(ofn.lpstrFile);
				if (!success) {
					MessageBox(NULL, "Error: Could not load patch file :-(", "Load Patch", MB_OK);
				}
			}
		}
		*/
	}
	bool saveHit = false;
	if (myMouseDownX > SAVE_PATCH_X_SCALED && myMouseDownX < SAVE_PATCH_X_SCALED + SAVE_PATCH_W_SCALED) {
		if (myMouseDownY > SAVE_PATCH_Y_SCALED && myMouseDownY < SAVE_PATCH_Y_SCALED + SAVE_PATCH_H_SCALED) {
			saveHit = true;
		}
	}
	if (saveHit) {
		// Save file
		char szFile[1024];
		OPENFILENAME ofn;
		ZeroMemory(&ofn, sizeof(ofn));
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = NULL;
		ofn.lpstrFile = szFile;
		ofn.lpstrFile[0] = '\0';
		ofn.lpstrFilter = "Repatch\0*.repatch\0";
		ofn.lpstrDefExt = "repatch";
		ofn.nMaxFile = sizeof(szFile);
		ofn.lpstrInitialDir = NULL;
		ofn.lpfnHook = SaveOFNHookProc;
		ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_EXPLORER | OFN_ENABLEHOOK;
		openSaveEditor = this;
		GetSaveFileName(&ofn);
		if (ofn.lpstrFile[0] != '\0') {
			char drive[64];
			char ext[64];
			char folder[MAX_PATH];
			char fname[MAX_PATH];
			_splitpath(ofn.lpstrFile, drive, folder, fname, ext);
			if (strcmp(ext, ".repatch") == 0) {
				bool success = saveRepatch(ofn.lpstrFile);
				if (success) {
					setPatchNameToEditorFromDSP(fname);

					directoryActive = true;
					strcpy(curDir, drive);
					strcat(curDir, folder);
					strcpy(curDirFilter, curDir);
					strcat(curDirFilter, "*.repatch");

					WIN32_FIND_DATA findFileData;
					HANDLE hFind;
					hFind = FindFirstFile(curDirFilter, &findFileData);
					if (hFind != INVALID_HANDLE_VALUE) {
						int i = 0;
						do {
							char filePath[MAX_PATH];
							strcpy(filePath, curDir);
							strcat(filePath, findFileData.cFileName);
							strcpy(curDirFileData[i], filePath);
							char dirFname[MAX_PATH];
							_splitpath(filePath, NULL, NULL, dirFname, NULL);
							if (strcmp(fname, dirFname) == 0) {
								curDirFileIndex = i;
							}
							i++;
						} while (FindNextFile(hFind, &findFileData));
						numFilesInCurDir = i;
						FindClose(hFind);
					}
				}
				else {
					MessageBox(NULL, "Error: Could not save patch file :-(", "Save Patch", MB_OK);
				}
			}
		}
	}
}

void editor_t::overlayPatchDisplay(HDC memDC) {
	RECT rect;
	rect.left = PATCH_DISPLAY_X_SCALED;
	rect.right = PATCH_DISPLAY_X_SCALED + PATCH_DISPLAY_W_SCALED;
	rect.top = PATCH_DISPLAY_Y_SCALED;
	rect.bottom = PATCH_DISPLAY_Y_SCALED + PATCH_DISPLAY_H_SCALED;

    float dpiScaleX = 1.0f;
    float dpiScaleY = 1.0f;
    HDC hdc = GetDC(myWindow);
    dpiScaleX = GetDeviceCaps(hdc, LOGPIXELSX) / 96.0f;
    dpiScaleY = GetDeviceCaps(hdc, LOGPIXELSY) / 96.0f;
    ReleaseDC(myWindow, hdc);

	HFONT hFont = CreateFont((int)(dpiScaleY * 14), (int)(dpiScaleX * 6), 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH, TEXT("Consolas"));
	SelectObject(memDC, hFont);
	SetTextColor(memDC, RGB(0, 0, 0));
	SetBkMode(memDC, TRANSPARENT);

	//SelectObject(memDC, GetStockObject(WHITE_BRUSH));
	//Rectangle(memDC, rect.left, rect.top, rect.right, rect.bottom);
	//SelectObject(memDC, GetStockObject(NULL_BRUSH));

	DrawText(memDC, patchName, -1, &rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	DeleteObject(hFont);
}

void editor_t::createToolTip(void) {
	// Create a tooltip.
	static const INITCOMMONCONTROLSEX iccex = { sizeof(INITCOMMONCONTROLSEX), ICC_TAB_CLASSES };
	if (InitCommonControlsEx(&iccex)) {
		hwndTT = CreateWindowEx(0, TOOLTIPS_CLASS, NULL, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 
								CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, myWindow, NULL, (HINSTANCE)hInstance, NULL);
		if (hwndTT) {
			SetWindowPos(hwndTT, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
			TOOLINFO ti = { TTTOOLINFOA_V2_SIZE, TTF_IDISHWND | TTF_SUBCLASS | TTF_ABSOLUTE | TTF_TRACK, myWindow, (UINT_PTR)myWindow };
			toolInfo = ti;
			toolInfo.lpszText = (LPTSTR)NULL;
			SendMessage(hwndTT, TTM_ADDTOOL, 0, (LPARAM)&toolInfo);
		}
	}
	SetTimer(myWindow,      // handle to main window 
		IDT_TIMER_TOOLTIP,  // timer identifier 
		100,                // 100-millisecond interval 
		(TIMERPROC)NULL);   // no timer callback 
}

// %GENERATE%
void editor_t::getToolTipInfo(int *x, int *y, char *text) {
    // active
    if (pitch_bend_knob->active) {
        double value = pitch_bend_knob->knobValue*20 + -10;
        sprintf(text, "Pitch Bend: %.1f", value);
        *x = pitch_bend_knob->xLoc;
        *y = pitch_bend_knob->yLoc + pitch_bend_knob->height + 4;
        return;
    }
    if (mod_wheel_knob->active) {
        double value = mod_wheel_knob->knobValue*10 + 0;
        sprintf(text, "Mod Wheel: %.1f", value);
        *x = mod_wheel_knob->xLoc;
        *y = mod_wheel_knob->yLoc + mod_wheel_knob->height + 4;
        return;
    }
    if (lfo_rate_normal_knob->active) {
        if (lfo_sync_knob->steppedValue == 0) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        if (lfo_sync_knob->steppedValue == 1) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        if (lfo_sync_knob->steppedValue == 2) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        *x = lfo_rate_normal_knob->xLoc;
        *y = lfo_rate_normal_knob->yLoc + lfo_rate_normal_knob->height + 4;
        return;
    }
    if (lfo_rate_synced_knob->active) {
        if (lfo_sync_knob->steppedValue == 3) {
            if (lfo_rate_synced_knob->steppedValue == 0) {
                sprintf(text, "LFO Rate Synced: 16/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 1) {
                sprintf(text, "LFO Rate Synced: 12/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 2) {
                sprintf(text, "LFO Rate Synced: 8/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 3) {
                sprintf(text, "LFO Rate Synced: 7/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 4) {
                sprintf(text, "LFO Rate Synced: 3/2");
            }
            if (lfo_rate_synced_knob->steppedValue == 5) {
                sprintf(text, "LFO Rate Synced: 5/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 6) {
                sprintf(text, "LFO Rate Synced: 4/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 7) {
                sprintf(text, "LFO Rate Synced: 3/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 8) {
                sprintf(text, "LFO Rate Synced: 1/2");
            }
            if (lfo_rate_synced_knob->steppedValue == 9) {
                sprintf(text, "LFO Rate Synced: 3/8");
            }
            if (lfo_rate_synced_knob->steppedValue == 10) {
                sprintf(text, "LFO Rate Synced: 1/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 11) {
                sprintf(text, "LFO Rate Synced: 3/16");
            }
            if (lfo_rate_synced_knob->steppedValue == 12) {
                sprintf(text, "LFO Rate Synced: 1/8T");
            }
            if (lfo_rate_synced_knob->steppedValue == 13) {
                sprintf(text, "LFO Rate Synced: 1/8");
            }
            if (lfo_rate_synced_knob->steppedValue == 14) {
                sprintf(text, "LFO Rate Synced: 1/16T");
            }
            if (lfo_rate_synced_knob->steppedValue == 15) {
                sprintf(text, "LFO Rate Synced: 1/16");
            }
            if (lfo_rate_synced_knob->steppedValue == 16) {
                sprintf(text, "LFO Rate Synced: 1/32T");
            }
            if (lfo_rate_synced_knob->steppedValue == 17) {
                sprintf(text, "LFO Rate Synced: 1/32");
            }
            if (lfo_rate_synced_knob->steppedValue == 18) {
                sprintf(text, "LFO Rate Synced: 1/64");
            }
            if (lfo_rate_synced_knob->steppedValue == 19) {
                sprintf(text, "LFO Rate Synced: 1/128");
            }
        }
        *x = lfo_rate_synced_knob->xLoc;
        *y = lfo_rate_synced_knob->yLoc + lfo_rate_synced_knob->height + 4;
        return;
    }
    if (lfo_sync_knob->active) {
        if (lfo_sync_knob->steppedValue == 0) {
            sprintf(text, "LFO Sync: Free");
        }
        if (lfo_sync_knob->steppedValue == 1) {
            sprintf(text, "LFO Sync: Gate");
        }
        if (lfo_sync_knob->steppedValue == 2) {
            sprintf(text, "LFO Sync: KB");
        }
        if (lfo_sync_knob->steppedValue == 3) {
            sprintf(text, "LFO Sync: Sync");
        }
        *x = lfo_sync_knob->xLoc;
        *y = lfo_sync_knob->yLoc + lfo_sync_knob->height + 4;
        return;
    }
    if (fine_tune_knob->active) {
        double value = fine_tune_knob->knobValue*6 + -3;
        sprintf(text, "Fine Tune: %.2f", value);
        *x = fine_tune_knob->xLoc;
        *y = fine_tune_knob->yLoc + fine_tune_knob->height + 4;
        return;
    }
    if (glide_rate_knob->active) {
        double value = glide_rate_knob->knobValue*10 + 0;
        sprintf(text, "Glide Rate: %.1f", value);
        *x = glide_rate_knob->xLoc;
        *y = glide_rate_knob->yLoc + glide_rate_knob->height + 4;
        return;
    }
    if (mw_source_knob->active) {
        if (mw_source_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Source: Triangle");
        }
        if (mw_source_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Source: Square");
        }
        if (mw_source_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Source: OSC 3");
        }
        if (mw_source_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Source: S+H");
        }
        if (mw_source_knob->steppedValue == 4) {
            sprintf(text, "Mod Wheel Source: Programmer");
        }
        *x = mw_source_knob->xLoc;
        *y = mw_source_knob->yLoc + mw_source_knob->height + 4;
        return;
    }
    if (mw_destination_knob->active) {
        if (mw_destination_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Destination: Pitch");
        }
        if (mw_destination_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Destination: OSC 2");
        }
        if (mw_destination_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Destination: OSC 3");
        }
        if (mw_destination_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Destination: Filter");
        }
        if (mw_destination_knob->steppedValue == 4) {
            sprintf(text, "Mod Wheel Destination: Wave");
        }
        if (mw_destination_knob->steppedValue == 5) {
            sprintf(text, "Mod Wheel Destination: Programmer");
        }
        *x = mw_destination_knob->xLoc;
        *y = mw_destination_knob->yLoc + mw_destination_knob->height + 4;
        return;
    }
    if (mw_shaping_knob->active) {
        if (mw_shaping_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Shaping: Filter Envelope");
        }
        if (mw_shaping_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Shaping: Velocity");
        }
        if (mw_shaping_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Shaping: Pressure");
        }
        if (mw_shaping_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Shaping: Programmer");
        }
        *x = mw_shaping_knob->xLoc;
        *y = mw_shaping_knob->yLoc + mw_shaping_knob->height + 4;
        return;
    }
    if (mw_amount_knob->active) {
        double value = mw_amount_knob->knobValue*10 + 0;
        sprintf(text, "Mod Wheel Amount: %.1f", value);
        *x = mw_amount_knob->xLoc;
        *y = mw_amount_knob->yLoc + mw_amount_knob->height + 4;
        return;
    }
    if (on_source_knob->active) {
        if (on_source_knob->steppedValue == 0) {
            sprintf(text, "On Source: Triangle");
        }
        if (on_source_knob->steppedValue == 1) {
            sprintf(text, "On Source: Square");
        }
        if (on_source_knob->steppedValue == 2) {
            sprintf(text, "On Source: OSC 3");
        }
        if (on_source_knob->steppedValue == 3) {
            sprintf(text, "On Source: S+H");
        }
        if (on_source_knob->steppedValue == 4) {
            sprintf(text, "On Source: Programmer");
        }
        *x = on_source_knob->xLoc;
        *y = on_source_knob->yLoc + on_source_knob->height + 4;
        return;
    }
    if (on_destination_knob->active) {
        if (on_destination_knob->steppedValue == 0) {
            sprintf(text, "On Destination: Pitch");
        }
        if (on_destination_knob->steppedValue == 1) {
            sprintf(text, "On Destination: OSC 2");
        }
        if (on_destination_knob->steppedValue == 2) {
            sprintf(text, "On Destination: OSC 3");
        }
        if (on_destination_knob->steppedValue == 3) {
            sprintf(text, "On Destination: Filter");
        }
        if (on_destination_knob->steppedValue == 4) {
            sprintf(text, "On Destination: Wave");
        }
        if (on_destination_knob->steppedValue == 5) {
            sprintf(text, "On Destination: Programmer");
        }
        *x = on_destination_knob->xLoc;
        *y = on_destination_knob->yLoc + on_destination_knob->height + 4;
        return;
    }
    if (on_shaping_knob->active) {
        if (on_shaping_knob->steppedValue == 0) {
            sprintf(text, "On Shaping: Filter Envelope");
        }
        if (on_shaping_knob->steppedValue == 1) {
            sprintf(text, "On Shaping: Velocity");
        }
        if (on_shaping_knob->steppedValue == 2) {
            sprintf(text, "On Shaping: Pressure");
        }
        if (on_shaping_knob->steppedValue == 3) {
            sprintf(text, "On Shaping: Programmer");
        }
        *x = on_shaping_knob->xLoc;
        *y = on_shaping_knob->yLoc + on_shaping_knob->height + 4;
        return;
    }
    if (on_amount_knob->active) {
        double value = on_amount_knob->knobValue*10 + 0;
        sprintf(text, "On Amount: %.1f", value);
        *x = on_amount_knob->xLoc;
        *y = on_amount_knob->yLoc + on_amount_knob->height + 4;
        return;
    }
    if (osc1_octave_knob->active) {
        if (osc1_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 Octave: 32'");
        }
        if (osc1_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 Octave: 16'");
        }
        if (osc1_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 1 Octave: 8'");
        }
        if (osc1_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 1 Octave: 4'");
        }
        if (osc1_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 1 Octave: 2'");
        }
        if (osc1_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 1 Octave: 1'");
        }
        *x = osc1_octave_knob->xLoc;
        *y = osc1_octave_knob->yLoc + osc1_octave_knob->height + 4;
        return;
    }
    if (osc1_wave_knob->active) {
        double value = osc1_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 1 Wave: %.1f", value);
        *x = osc1_wave_knob->xLoc;
        *y = osc1_wave_knob->yLoc + osc1_wave_knob->height + 4;
        return;
    }
    if (one_two_sync_knob->active) {
        if (one_two_sync_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 - Osc 2 Sync: Off");
        }
        if (one_two_sync_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 - Osc 2 Sync: On");
        }
        *x = one_two_sync_knob->xLoc;
        *y = one_two_sync_knob->yLoc + one_two_sync_knob->height + 4;
        return;
    }
    if (osc2_freq_normal_knob->active) {
        if (osc2_freq_sensitivity_knob->steppedValue == 0) {
            double value = osc2_freq_normal_knob->knobValue*14 + -7;
            sprintf(text, "Osc 2 Frequency: %.1f semitones", value);
        }
        *x = osc2_freq_normal_knob->xLoc;
        *y = osc2_freq_normal_knob->yLoc + osc2_freq_normal_knob->height + 4;
        return;
    }
    if (osc2_freq_sensitive_knob->active) {
        if (osc2_freq_sensitivity_knob->steppedValue == 1) {
            double value = osc2_freq_sensitive_knob->knobValue*1.4 + -0.7;
            sprintf(text, "Osc 2 Frequency Fine: %.2f semitones", value);
        }
        *x = osc2_freq_sensitive_knob->xLoc;
        *y = osc2_freq_sensitive_knob->yLoc + osc2_freq_sensitive_knob->height + 4;
        return;
    }
    if (osc2_freq_semitones_knob->active) {
        if (osc2_freq_sensitivity_knob->steppedValue == 2) {
            int value = osc2_freq_semitones_knob->steppedValue + -7;
            sprintf(text, "Osc 2 Frequency Semi: %d semitones", value);
        }
        *x = osc2_freq_semitones_knob->xLoc;
        *y = osc2_freq_semitones_knob->yLoc + osc2_freq_semitones_knob->height + 4;
        return;
    }
    if (osc2_octave_knob->active) {
        if (osc2_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 Octave: 32'");
        }
        if (osc2_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 Octave: 16'");
        }
        if (osc2_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 2 Octave: 8'");
        }
        if (osc2_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 2 Octave: 4'");
        }
        if (osc2_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 2 Octave: 2'");
        }
        if (osc2_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 2 Octave: 1'");
        }
        *x = osc2_octave_knob->xLoc;
        *y = osc2_octave_knob->yLoc + osc2_octave_knob->height + 4;
        return;
    }
    if (osc2_wave_knob->active) {
        double value = osc2_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 2 Wave: %.1f", value);
        *x = osc2_wave_knob->xLoc;
        *y = osc2_wave_knob->yLoc + osc2_wave_knob->height + 4;
        return;
    }
    if (osc3_freq_normal_knob->active) {
        if (osc3_freq_sensitivity_knob->steppedValue == 0) {
            double value = osc3_freq_normal_knob->knobValue*14 + -7;
            sprintf(text, "Osc 3 Frequency: %.1f semitones", value);
        }
        *x = osc3_freq_normal_knob->xLoc;
        *y = osc3_freq_normal_knob->yLoc + osc3_freq_normal_knob->height + 4;
        return;
    }
    if (osc3_freq_sensitive_knob->active) {
        if (osc3_freq_sensitivity_knob->steppedValue == 1) {
            double value = osc3_freq_sensitive_knob->knobValue*1.4 + -0.7;
            sprintf(text, "Osc 3 Frequency Fine: %.2f semitones", value);
        }
        *x = osc3_freq_sensitive_knob->xLoc;
        *y = osc3_freq_sensitive_knob->yLoc + osc3_freq_sensitive_knob->height + 4;
        return;
    }
    if (osc3_freq_semitones_knob->active) {
        if (osc3_freq_sensitivity_knob->steppedValue == 2) {
            int value = osc3_freq_semitones_knob->steppedValue + -7;
            sprintf(text, "Osc 3 Frequency Semi: %d semitones", value);
        }
        *x = osc3_freq_semitones_knob->xLoc;
        *y = osc3_freq_semitones_knob->yLoc + osc3_freq_semitones_knob->height + 4;
        return;
    }
    if (osc3_octave_knob->active) {
        if (osc3_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Octave: 32'");
        }
        if (osc3_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Octave: 16'");
        }
        if (osc3_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 3 Octave: 8'");
        }
        if (osc3_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 3 Octave: 4'");
        }
        if (osc3_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 3 Octave: 2'");
        }
        if (osc3_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 3 Octave: 1'");
        }
        *x = osc3_octave_knob->xLoc;
        *y = osc3_octave_knob->yLoc + osc3_octave_knob->height + 4;
        return;
    }
    if (osc3_wave_knob->active) {
        double value = osc3_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 3 Wave: %.1f", value);
        *x = osc3_wave_knob->xLoc;
        *y = osc3_wave_knob->yLoc + osc3_wave_knob->height + 4;
        return;
    }
    if (three_one_fm_knob->active) {
        if (three_one_fm_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 - Osc 1 FM: Off");
        }
        if (three_one_fm_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 - Osc 1 FM: On");
        }
        *x = three_one_fm_knob->xLoc;
        *y = three_one_fm_knob->yLoc + three_one_fm_knob->height + 4;
        return;
    }
    if (three_kb_control_knob->active) {
        if (three_kb_control_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 KB Control: On");
        }
        if (three_kb_control_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 KB Control: Off");
        }
        *x = three_kb_control_knob->xLoc;
        *y = three_kb_control_knob->yLoc + three_kb_control_knob->height + 4;
        return;
    }
    if (three_frequency_knob->active) {
        if (three_frequency_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Frequency Range: Hi");
        }
        if (three_frequency_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Frequency Range: Lo");
        }
        *x = three_frequency_knob->xLoc;
        *y = three_frequency_knob->yLoc + three_frequency_knob->height + 4;
        return;
    }
    if (osc1_mix_knob->active) {
        double value = osc1_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 1 Volume: %.1f", value);
        *x = osc1_mix_knob->xLoc;
        *y = osc1_mix_knob->yLoc + osc1_mix_knob->height + 4;
        return;
    }
    if (osc1_on_knob->active) {
        if (osc1_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 On: Off");
        }
        if (osc1_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 On: On");
        }
        *x = osc1_on_knob->xLoc;
        *y = osc1_on_knob->yLoc + osc1_on_knob->height + 4;
        return;
    }
    if (osc2_mix_knob->active) {
        double value = osc2_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 2 Volume: %.1f", value);
        *x = osc2_mix_knob->xLoc;
        *y = osc2_mix_knob->yLoc + osc2_mix_knob->height + 4;
        return;
    }
    if (osc2_on_knob->active) {
        if (osc2_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 On: Off");
        }
        if (osc2_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 On: On");
        }
        *x = osc2_on_knob->xLoc;
        *y = osc2_on_knob->yLoc + osc2_on_knob->height + 4;
        return;
    }
    if (osc3_mix_knob->active) {
        double value = osc3_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 3 Volume: %.1f", value);
        *x = osc3_mix_knob->xLoc;
        *y = osc3_mix_knob->yLoc + osc3_mix_knob->height + 4;
        return;
    }
    if (osc3_on_knob->active) {
        if (osc3_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 On: Off");
        }
        if (osc3_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 On: On");
        }
        *x = osc3_on_knob->xLoc;
        *y = osc3_on_knob->yLoc + osc3_on_knob->height + 4;
        return;
    }
    if (noise_mix_knob->active) {
        double value = noise_mix_knob->knobValue*10 + 0;
        sprintf(text, "Noise Volume: %.1f", value);
        *x = noise_mix_knob->xLoc;
        *y = noise_mix_knob->yLoc + noise_mix_knob->height + 4;
        return;
    }
    if (noise_on_knob->active) {
        if (noise_on_knob->steppedValue == 0) {
            sprintf(text, "Noise On: Off");
        }
        if (noise_on_knob->steppedValue == 1) {
            sprintf(text, "Noise On: On");
        }
        *x = noise_on_knob->xLoc;
        *y = noise_on_knob->yLoc + noise_on_knob->height + 4;
        return;
    }
    if (cutoff_knob->active) {
        sprintf(text, "Cutoff: %.0f Hz", 20*pow(2, 9.2288186904958808771943778029266*cutoff_knob->knobValue));
        *x = cutoff_knob->xLoc;
        *y = cutoff_knob->yLoc + cutoff_knob->height + 4;
        return;
    }
    if (spacing_knob->active) {
        double value = spacing_knob->knobValue*6 + -3;
        sprintf(text, "Spacing: %.1f", value);
        *x = spacing_knob->xLoc;
        *y = spacing_knob->yLoc + spacing_knob->height + 4;
        return;
    }
    if (resonance_knob->active) {
        double value = resonance_knob->knobValue*10 + 0;
        sprintf(text, "Resonance: %.1f", value);
        *x = resonance_knob->xLoc;
        *y = resonance_knob->yLoc + resonance_knob->height + 4;
        return;
    }
    if (kb_cont_amount_knob->active) {
        double value = kb_cont_amount_knob->knobValue*10 + 0;
        sprintf(text, "Keyboard Control Amount: %.1f", value);
        *x = kb_cont_amount_knob->xLoc;
        *y = kb_cont_amount_knob->yLoc + kb_cont_amount_knob->height + 4;
        return;
    }
    if (mode_knob->active) {
        if (mode_knob->steppedValue == 0) {
            sprintf(text, "Filter Mode: Dual LP");
        }
        if (mode_knob->steppedValue == 1) {
            sprintf(text, "Filter Mode: HP/LP");
        }
        *x = mode_knob->xLoc;
        *y = mode_knob->yLoc + mode_knob->height + 4;
        return;
    }
    if (filter_attack_knob->active) {
        sprintf(text, "Filter Attack: %.3f s", pow(10, -3.0 + 4.0*filter_attack_knob->knobValue));
        *x = filter_attack_knob->xLoc;
        *y = filter_attack_knob->yLoc + filter_attack_knob->height + 4;
        return;
    }
    if (filter_decay_knob->active) {
        sprintf(text, "Filter Decay: %.3f s", pow(10, -3.0 + 4.0*filter_decay_knob->knobValue));
        *x = filter_decay_knob->xLoc;
        *y = filter_decay_knob->yLoc + filter_decay_knob->height + 4;
        return;
    }
    if (filter_sustain_knob->active) {
        double value = filter_sustain_knob->knobValue*10 + 0;
        sprintf(text, "Filter Sustain: %.1f", value);
        *x = filter_sustain_knob->xLoc;
        *y = filter_sustain_knob->yLoc + filter_sustain_knob->height + 4;
        return;
    }
    if (filter_release_knob->active) {
        sprintf(text, "Filter Release: %.3f s", pow(10, -3.0 + 4.0*filter_release_knob->knobValue));
        *x = filter_release_knob->xLoc;
        *y = filter_release_knob->yLoc + filter_release_knob->height + 4;
        return;
    }
    if (filter_amount_knob->active) {
        double value = filter_amount_knob->knobValue*10 + -5;
        sprintf(text, "Amount to Filter: %.1f", value);
        *x = filter_amount_knob->xLoc;
        *y = filter_amount_knob->yLoc + filter_amount_knob->height + 4;
        return;
    }
    if (volume_attack_knob->active) {
        sprintf(text, "Volume Attack: %.3f s", pow(10, -3.0 + 4.0*volume_attack_knob->knobValue));
        *x = volume_attack_knob->xLoc;
        *y = volume_attack_knob->yLoc + volume_attack_knob->height + 4;
        return;
    }
    if (volume_decay_knob->active) {
        sprintf(text, "Volume Decay: %.3f s", pow(10, -3.0 + 4.0*volume_decay_knob->knobValue));
        *x = volume_decay_knob->xLoc;
        *y = volume_decay_knob->yLoc + volume_decay_knob->height + 4;
        return;
    }
    if (volume_sustain_knob->active) {
        double value = volume_sustain_knob->knobValue*10 + 0;
        sprintf(text, "Volume Sustain: %.1f", value);
        *x = volume_sustain_knob->xLoc;
        *y = volume_sustain_knob->yLoc + volume_sustain_knob->height + 4;
        return;
    }
    if (volume_release_knob->active) {
        sprintf(text, "Volume Release: %.3f s", pow(10, -3.0 + 4.0*volume_release_knob->knobValue));
        *x = volume_release_knob->xLoc;
        *y = volume_release_knob->yLoc + volume_release_knob->height + 4;
        return;
    }
    if (master_volume_knob->active) {
        double value = master_volume_knob->knobValue*10 + 0;
        sprintf(text, "Master Volume: %.1f", value);
        *x = master_volume_knob->xLoc;
        *y = master_volume_knob->yLoc + master_volume_knob->height + 4;
        return;
    }
    if (osc2_freq_sensitivity_knob->active) {
        if (osc2_freq_sensitivity_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 Frequency Mode: Normal");
        }
        if (osc2_freq_sensitivity_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 Frequency Mode: Fine");
        }
        if (osc2_freq_sensitivity_knob->steppedValue == 2) {
            sprintf(text, "Osc 2 Frequency Mode: Semitones");
        }
        *x = osc2_freq_sensitivity_knob->xLoc;
        *y = osc2_freq_sensitivity_knob->yLoc + osc2_freq_sensitivity_knob->height + 4;
        return;
    }
    if (osc3_freq_sensitivity_knob->active) {
        if (osc3_freq_sensitivity_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Frequency Mode: Normal");
        }
        if (osc3_freq_sensitivity_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Frequency Mode: Fine");
        }
        if (osc3_freq_sensitivity_knob->steppedValue == 2) {
            sprintf(text, "Osc 3 Frequency Mode: Semitones");
        }
        *x = osc3_freq_sensitivity_knob->xLoc;
        *y = osc3_freq_sensitivity_knob->yLoc + osc3_freq_sensitivity_knob->height + 4;
        return;
    }
    if (release_on_knob->active) {
        if (release_on_knob->steppedValue == 0) {
            sprintf(text, "Release On: Off");
        }
        if (release_on_knob->steppedValue == 1) {
            sprintf(text, "Release On: On");
        }
        *x = release_on_knob->xLoc;
        *y = release_on_knob->yLoc + release_on_knob->height + 4;
        return;
    }
    // hovering
    if (pitch_range_popup->hovering) {
        if (pitch_range_popup->selectedItem == 0) {
            sprintf(text, "Pitch Bend Range: 1");
        }
        if (pitch_range_popup->selectedItem == 1) {
            sprintf(text, "Pitch Bend Range: 2");
        }
        if (pitch_range_popup->selectedItem == 2) {
            sprintf(text, "Pitch Bend Range: 3");
        }
        if (pitch_range_popup->selectedItem == 3) {
            sprintf(text, "Pitch Bend Range: 4");
        }
        if (pitch_range_popup->selectedItem == 4) {
            sprintf(text, "Pitch Bend Range: 5");
        }
        if (pitch_range_popup->selectedItem == 5) {
            sprintf(text, "Pitch Bend Range: 6");
        }
        if (pitch_range_popup->selectedItem == 6) {
            sprintf(text, "Pitch Bend Range: 7");
        }
        if (pitch_range_popup->selectedItem == 7) {
            sprintf(text, "Pitch Bend Range: 8");
        }
        if (pitch_range_popup->selectedItem == 8) {
            sprintf(text, "Pitch Bend Range: 9");
        }
        if (pitch_range_popup->selectedItem == 9) {
            sprintf(text, "Pitch Bend Range: 10");
        }
        if (pitch_range_popup->selectedItem == 10) {
            sprintf(text, "Pitch Bend Range: 11");
        }
        if (pitch_range_popup->selectedItem == 11) {
            sprintf(text, "Pitch Bend Range: 12");
        }
        if (pitch_range_popup->selectedItem == 12) {
            sprintf(text, "Pitch Bend Range: 13");
        }
        if (pitch_range_popup->selectedItem == 13) {
            sprintf(text, "Pitch Bend Range: 14");
        }
        if (pitch_range_popup->selectedItem == 14) {
            sprintf(text, "Pitch Bend Range: 15");
        }
        if (pitch_range_popup->selectedItem == 15) {
            sprintf(text, "Pitch Bend Range: 16");
        }
        if (pitch_range_popup->selectedItem == 16) {
            sprintf(text, "Pitch Bend Range: 17");
        }
        if (pitch_range_popup->selectedItem == 17) {
            sprintf(text, "Pitch Bend Range: 18");
        }
        if (pitch_range_popup->selectedItem == 18) {
            sprintf(text, "Pitch Bend Range: 19");
        }
        if (pitch_range_popup->selectedItem == 19) {
            sprintf(text, "Pitch Bend Range: 20");
        }
        if (pitch_range_popup->selectedItem == 20) {
            sprintf(text, "Pitch Bend Range: 21");
        }
        if (pitch_range_popup->selectedItem == 21) {
            sprintf(text, "Pitch Bend Range: 22");
        }
        if (pitch_range_popup->selectedItem == 22) {
            sprintf(text, "Pitch Bend Range: 23");
        }
        if (pitch_range_popup->selectedItem == 23) {
            sprintf(text, "Pitch Bend Range: 24");
        }
        *x = pitch_range_popup->xLoc;
        *y = pitch_range_popup->yLoc + pitch_range_popup->height + 20;
        return;
    }
    if (pitch_bend_knob->hovering) {
        double value = pitch_bend_knob->knobValue*20 + -10;
        sprintf(text, "Pitch Bend: %.1f", value);
        *x = pitch_bend_knob->xLoc;
        *y = pitch_bend_knob->yLoc + pitch_bend_knob->height + 4;
        return;
    }
    if (mod_wheel_knob->hovering) {
        double value = mod_wheel_knob->knobValue*10 + 0;
        sprintf(text, "Mod Wheel: %.1f", value);
        *x = mod_wheel_knob->xLoc;
        *y = mod_wheel_knob->yLoc + mod_wheel_knob->height + 4;
        return;
    }
    if (lfo_rate_normal_knob->hovering) {
        if (lfo_sync_knob->steppedValue == 0) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        if (lfo_sync_knob->steppedValue == 1) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        if (lfo_sync_knob->steppedValue == 2) {
            sprintf(text, "LFO Rate: %.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*lfo_rate_normal_knob->knobValue));
        }
        *x = lfo_rate_normal_knob->xLoc;
        *y = lfo_rate_normal_knob->yLoc + lfo_rate_normal_knob->height + 4;
        return;
    }
    if (lfo_rate_synced_knob->hovering) {
        if (lfo_sync_knob->steppedValue == 3) {
            if (lfo_rate_synced_knob->steppedValue == 0) {
                sprintf(text, "LFO Rate Synced: 16/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 1) {
                sprintf(text, "LFO Rate Synced: 12/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 2) {
                sprintf(text, "LFO Rate Synced: 8/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 3) {
                sprintf(text, "LFO Rate Synced: 7/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 4) {
                sprintf(text, "LFO Rate Synced: 3/2");
            }
            if (lfo_rate_synced_knob->steppedValue == 5) {
                sprintf(text, "LFO Rate Synced: 5/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 6) {
                sprintf(text, "LFO Rate Synced: 4/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 7) {
                sprintf(text, "LFO Rate Synced: 3/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 8) {
                sprintf(text, "LFO Rate Synced: 1/2");
            }
            if (lfo_rate_synced_knob->steppedValue == 9) {
                sprintf(text, "LFO Rate Synced: 3/8");
            }
            if (lfo_rate_synced_knob->steppedValue == 10) {
                sprintf(text, "LFO Rate Synced: 1/4");
            }
            if (lfo_rate_synced_knob->steppedValue == 11) {
                sprintf(text, "LFO Rate Synced: 3/16");
            }
            if (lfo_rate_synced_knob->steppedValue == 12) {
                sprintf(text, "LFO Rate Synced: 1/8T");
            }
            if (lfo_rate_synced_knob->steppedValue == 13) {
                sprintf(text, "LFO Rate Synced: 1/8");
            }
            if (lfo_rate_synced_knob->steppedValue == 14) {
                sprintf(text, "LFO Rate Synced: 1/16T");
            }
            if (lfo_rate_synced_knob->steppedValue == 15) {
                sprintf(text, "LFO Rate Synced: 1/16");
            }
            if (lfo_rate_synced_knob->steppedValue == 16) {
                sprintf(text, "LFO Rate Synced: 1/32T");
            }
            if (lfo_rate_synced_knob->steppedValue == 17) {
                sprintf(text, "LFO Rate Synced: 1/32");
            }
            if (lfo_rate_synced_knob->steppedValue == 18) {
                sprintf(text, "LFO Rate Synced: 1/64");
            }
            if (lfo_rate_synced_knob->steppedValue == 19) {
                sprintf(text, "LFO Rate Synced: 1/128");
            }
        }
        *x = lfo_rate_synced_knob->xLoc;
        *y = lfo_rate_synced_knob->yLoc + lfo_rate_synced_knob->height + 4;
        return;
    }
    if (lfo_sync_knob->hovering) {
        if (lfo_sync_knob->steppedValue == 0) {
            sprintf(text, "LFO Sync: Free");
        }
        if (lfo_sync_knob->steppedValue == 1) {
            sprintf(text, "LFO Sync: Gate");
        }
        if (lfo_sync_knob->steppedValue == 2) {
            sprintf(text, "LFO Sync: KB");
        }
        if (lfo_sync_knob->steppedValue == 3) {
            sprintf(text, "LFO Sync: Sync");
        }
        *x = lfo_sync_knob->xLoc;
        *y = lfo_sync_knob->yLoc + lfo_sync_knob->height + 4;
        return;
    }
    if (fine_tune_knob->hovering) {
        double value = fine_tune_knob->knobValue*6 + -3;
        sprintf(text, "Fine Tune: %.2f", value);
        *x = fine_tune_knob->xLoc;
        *y = fine_tune_knob->yLoc + fine_tune_knob->height + 4;
        return;
    }
    if (glide_rate_knob->hovering) {
        double value = glide_rate_knob->knobValue*10 + 0;
        sprintf(text, "Glide Rate: %.1f", value);
        *x = glide_rate_knob->xLoc;
        *y = glide_rate_knob->yLoc + glide_rate_knob->height + 4;
        return;
    }
    if (mw_source_knob->hovering) {
        if (mw_source_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Source: Triangle");
        }
        if (mw_source_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Source: Square");
        }
        if (mw_source_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Source: OSC 3");
        }
        if (mw_source_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Source: S+H");
        }
        if (mw_source_knob->steppedValue == 4) {
            sprintf(text, "Mod Wheel Source: Programmer");
        }
        *x = mw_source_knob->xLoc;
        *y = mw_source_knob->yLoc + mw_source_knob->height + 4;
        return;
    }
    if (mw_destination_knob->hovering) {
        if (mw_destination_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Destination: Pitch");
        }
        if (mw_destination_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Destination: OSC 2");
        }
        if (mw_destination_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Destination: OSC 3");
        }
        if (mw_destination_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Destination: Filter");
        }
        if (mw_destination_knob->steppedValue == 4) {
            sprintf(text, "Mod Wheel Destination: Wave");
        }
        if (mw_destination_knob->steppedValue == 5) {
            sprintf(text, "Mod Wheel Destination: Programmer");
        }
        *x = mw_destination_knob->xLoc;
        *y = mw_destination_knob->yLoc + mw_destination_knob->height + 4;
        return;
    }
    if (mw_shaping_knob->hovering) {
        if (mw_shaping_knob->steppedValue == 0) {
            sprintf(text, "Mod Wheel Shaping: Filter Envelope");
        }
        if (mw_shaping_knob->steppedValue == 1) {
            sprintf(text, "Mod Wheel Shaping: Velocity");
        }
        if (mw_shaping_knob->steppedValue == 2) {
            sprintf(text, "Mod Wheel Shaping: Pressure");
        }
        if (mw_shaping_knob->steppedValue == 3) {
            sprintf(text, "Mod Wheel Shaping: Programmer");
        }
        *x = mw_shaping_knob->xLoc;
        *y = mw_shaping_knob->yLoc + mw_shaping_knob->height + 4;
        return;
    }
    if (mw_amount_knob->hovering) {
        double value = mw_amount_knob->knobValue*10 + 0;
        sprintf(text, "Mod Wheel Amount: %.1f", value);
        *x = mw_amount_knob->xLoc;
        *y = mw_amount_knob->yLoc + mw_amount_knob->height + 4;
        return;
    }
    if (on_source_knob->hovering) {
        if (on_source_knob->steppedValue == 0) {
            sprintf(text, "On Source: Triangle");
        }
        if (on_source_knob->steppedValue == 1) {
            sprintf(text, "On Source: Square");
        }
        if (on_source_knob->steppedValue == 2) {
            sprintf(text, "On Source: OSC 3");
        }
        if (on_source_knob->steppedValue == 3) {
            sprintf(text, "On Source: S+H");
        }
        if (on_source_knob->steppedValue == 4) {
            sprintf(text, "On Source: Programmer");
        }
        *x = on_source_knob->xLoc;
        *y = on_source_knob->yLoc + on_source_knob->height + 4;
        return;
    }
    if (on_destination_knob->hovering) {
        if (on_destination_knob->steppedValue == 0) {
            sprintf(text, "On Destination: Pitch");
        }
        if (on_destination_knob->steppedValue == 1) {
            sprintf(text, "On Destination: OSC 2");
        }
        if (on_destination_knob->steppedValue == 2) {
            sprintf(text, "On Destination: OSC 3");
        }
        if (on_destination_knob->steppedValue == 3) {
            sprintf(text, "On Destination: Filter");
        }
        if (on_destination_knob->steppedValue == 4) {
            sprintf(text, "On Destination: Wave");
        }
        if (on_destination_knob->steppedValue == 5) {
            sprintf(text, "On Destination: Programmer");
        }
        *x = on_destination_knob->xLoc;
        *y = on_destination_knob->yLoc + on_destination_knob->height + 4;
        return;
    }
    if (on_shaping_knob->hovering) {
        if (on_shaping_knob->steppedValue == 0) {
            sprintf(text, "On Shaping: Filter Envelope");
        }
        if (on_shaping_knob->steppedValue == 1) {
            sprintf(text, "On Shaping: Velocity");
        }
        if (on_shaping_knob->steppedValue == 2) {
            sprintf(text, "On Shaping: Pressure");
        }
        if (on_shaping_knob->steppedValue == 3) {
            sprintf(text, "On Shaping: Programmer");
        }
        *x = on_shaping_knob->xLoc;
        *y = on_shaping_knob->yLoc + on_shaping_knob->height + 4;
        return;
    }
    if (on_amount_knob->hovering) {
        double value = on_amount_knob->knobValue*10 + 0;
        sprintf(text, "On Amount: %.1f", value);
        *x = on_amount_knob->xLoc;
        *y = on_amount_knob->yLoc + on_amount_knob->height + 4;
        return;
    }
    if (osc1_octave_knob->hovering) {
        if (osc1_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 Octave: 32'");
        }
        if (osc1_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 Octave: 16'");
        }
        if (osc1_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 1 Octave: 8'");
        }
        if (osc1_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 1 Octave: 4'");
        }
        if (osc1_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 1 Octave: 2'");
        }
        if (osc1_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 1 Octave: 1'");
        }
        *x = osc1_octave_knob->xLoc;
        *y = osc1_octave_knob->yLoc + osc1_octave_knob->height + 4;
        return;
    }
    if (osc1_wave_knob->hovering) {
        double value = osc1_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 1 Wave: %.1f", value);
        *x = osc1_wave_knob->xLoc;
        *y = osc1_wave_knob->yLoc + osc1_wave_knob->height + 4;
        return;
    }
    if (one_two_sync_knob->hovering) {
        if (one_two_sync_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 - Osc 2 Sync: Off");
        }
        if (one_two_sync_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 - Osc 2 Sync: On");
        }
        *x = one_two_sync_knob->xLoc;
        *y = one_two_sync_knob->yLoc + one_two_sync_knob->height + 4;
        return;
    }
    if (osc2_freq_normal_knob->hovering) {
        if (osc2_freq_sensitivity_knob->steppedValue == 0) {
            double value = osc2_freq_normal_knob->knobValue*14 + -7;
            sprintf(text, "Osc 2 Frequency: %.1f semitones", value);
        }
        *x = osc2_freq_normal_knob->xLoc;
        *y = osc2_freq_normal_knob->yLoc + osc2_freq_normal_knob->height + 4;
        return;
    }
    if (osc2_freq_sensitive_knob->hovering) {
        if (osc2_freq_sensitivity_knob->steppedValue == 1) {
            double value = osc2_freq_sensitive_knob->knobValue*1.4 + -0.7;
            sprintf(text, "Osc 2 Frequency Fine: %.2f semitones", value);
        }
        *x = osc2_freq_sensitive_knob->xLoc;
        *y = osc2_freq_sensitive_knob->yLoc + osc2_freq_sensitive_knob->height + 4;
        return;
    }
    if (osc2_freq_semitones_knob->hovering) {
        if (osc2_freq_sensitivity_knob->steppedValue == 2) {
            int value = osc2_freq_semitones_knob->steppedValue + -7;
            sprintf(text, "Osc 2 Frequency Semi: %d semitones", value);
        }
        *x = osc2_freq_semitones_knob->xLoc;
        *y = osc2_freq_semitones_knob->yLoc + osc2_freq_semitones_knob->height + 4;
        return;
    }
    if (osc2_octave_knob->hovering) {
        if (osc2_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 Octave: 32'");
        }
        if (osc2_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 Octave: 16'");
        }
        if (osc2_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 2 Octave: 8'");
        }
        if (osc2_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 2 Octave: 4'");
        }
        if (osc2_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 2 Octave: 2'");
        }
        if (osc2_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 2 Octave: 1'");
        }
        *x = osc2_octave_knob->xLoc;
        *y = osc2_octave_knob->yLoc + osc2_octave_knob->height + 4;
        return;
    }
    if (osc2_wave_knob->hovering) {
        double value = osc2_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 2 Wave: %.1f", value);
        *x = osc2_wave_knob->xLoc;
        *y = osc2_wave_knob->yLoc + osc2_wave_knob->height + 4;
        return;
    }
    if (osc3_freq_normal_knob->hovering) {
        if (osc3_freq_sensitivity_knob->steppedValue == 0) {
            double value = osc3_freq_normal_knob->knobValue*14 + -7;
            sprintf(text, "Osc 3 Frequency: %.1f semitones", value);
        }
        *x = osc3_freq_normal_knob->xLoc;
        *y = osc3_freq_normal_knob->yLoc + osc3_freq_normal_knob->height + 4;
        return;
    }
    if (osc3_freq_sensitive_knob->hovering) {
        if (osc3_freq_sensitivity_knob->steppedValue == 1) {
            double value = osc3_freq_sensitive_knob->knobValue*1.4 + -0.7;
            sprintf(text, "Osc 3 Frequency Fine: %.2f semitones", value);
        }
        *x = osc3_freq_sensitive_knob->xLoc;
        *y = osc3_freq_sensitive_knob->yLoc + osc3_freq_sensitive_knob->height + 4;
        return;
    }
    if (osc3_freq_semitones_knob->hovering) {
        if (osc3_freq_sensitivity_knob->steppedValue == 2) {
            int value = osc3_freq_semitones_knob->steppedValue + -7;
            sprintf(text, "Osc 3 Frequency Semi: %d semitones", value);
        }
        *x = osc3_freq_semitones_knob->xLoc;
        *y = osc3_freq_semitones_knob->yLoc + osc3_freq_semitones_knob->height + 4;
        return;
    }
    if (osc3_octave_knob->hovering) {
        if (osc3_octave_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Octave: 32'");
        }
        if (osc3_octave_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Octave: 16'");
        }
        if (osc3_octave_knob->steppedValue == 2) {
            sprintf(text, "Osc 3 Octave: 8'");
        }
        if (osc3_octave_knob->steppedValue == 3) {
            sprintf(text, "Osc 3 Octave: 4'");
        }
        if (osc3_octave_knob->steppedValue == 4) {
            sprintf(text, "Osc 3 Octave: 2'");
        }
        if (osc3_octave_knob->steppedValue == 5) {
            sprintf(text, "Osc 3 Octave: 1'");
        }
        *x = osc3_octave_knob->xLoc;
        *y = osc3_octave_knob->yLoc + osc3_octave_knob->height + 4;
        return;
    }
    if (osc3_wave_knob->hovering) {
        double value = osc3_wave_knob->knobValue*10 + 0;
        sprintf(text, "Osc 3 Wave: %.1f", value);
        *x = osc3_wave_knob->xLoc;
        *y = osc3_wave_knob->yLoc + osc3_wave_knob->height + 4;
        return;
    }
    if (three_one_fm_knob->hovering) {
        if (three_one_fm_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 - Osc 1 FM: Off");
        }
        if (three_one_fm_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 - Osc 1 FM: On");
        }
        *x = three_one_fm_knob->xLoc;
        *y = three_one_fm_knob->yLoc + three_one_fm_knob->height + 4;
        return;
    }
    if (three_kb_control_knob->hovering) {
        if (three_kb_control_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 KB Control: On");
        }
        if (three_kb_control_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 KB Control: Off");
        }
        *x = three_kb_control_knob->xLoc;
        *y = three_kb_control_knob->yLoc + three_kb_control_knob->height + 4;
        return;
    }
    if (three_frequency_knob->hovering) {
        if (three_frequency_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Frequency Range: Hi");
        }
        if (three_frequency_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Frequency Range: Lo");
        }
        *x = three_frequency_knob->xLoc;
        *y = three_frequency_knob->yLoc + three_frequency_knob->height + 4;
        return;
    }
    if (osc1_mix_knob->hovering) {
        double value = osc1_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 1 Volume: %.1f", value);
        *x = osc1_mix_knob->xLoc;
        *y = osc1_mix_knob->yLoc + osc1_mix_knob->height + 4;
        return;
    }
    if (osc1_on_knob->hovering) {
        if (osc1_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 1 On: Off");
        }
        if (osc1_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 1 On: On");
        }
        *x = osc1_on_knob->xLoc;
        *y = osc1_on_knob->yLoc + osc1_on_knob->height + 4;
        return;
    }
    if (osc2_mix_knob->hovering) {
        double value = osc2_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 2 Volume: %.1f", value);
        *x = osc2_mix_knob->xLoc;
        *y = osc2_mix_knob->yLoc + osc2_mix_knob->height + 4;
        return;
    }
    if (osc2_on_knob->hovering) {
        if (osc2_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 On: Off");
        }
        if (osc2_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 On: On");
        }
        *x = osc2_on_knob->xLoc;
        *y = osc2_on_knob->yLoc + osc2_on_knob->height + 4;
        return;
    }
    if (osc3_mix_knob->hovering) {
        double value = osc3_mix_knob->knobValue*10 + 0;
        sprintf(text, "Osc 3 Volume: %.1f", value);
        *x = osc3_mix_knob->xLoc;
        *y = osc3_mix_knob->yLoc + osc3_mix_knob->height + 4;
        return;
    }
    if (osc3_on_knob->hovering) {
        if (osc3_on_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 On: Off");
        }
        if (osc3_on_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 On: On");
        }
        *x = osc3_on_knob->xLoc;
        *y = osc3_on_knob->yLoc + osc3_on_knob->height + 4;
        return;
    }
    if (noise_mix_knob->hovering) {
        double value = noise_mix_knob->knobValue*10 + 0;
        sprintf(text, "Noise Volume: %.1f", value);
        *x = noise_mix_knob->xLoc;
        *y = noise_mix_knob->yLoc + noise_mix_knob->height + 4;
        return;
    }
    if (noise_on_knob->hovering) {
        if (noise_on_knob->steppedValue == 0) {
            sprintf(text, "Noise On: Off");
        }
        if (noise_on_knob->steppedValue == 1) {
            sprintf(text, "Noise On: On");
        }
        *x = noise_on_knob->xLoc;
        *y = noise_on_knob->yLoc + noise_on_knob->height + 4;
        return;
    }
    if (cutoff_knob->hovering) {
        sprintf(text, "Cutoff: %.0f Hz", 20*pow(2, 9.2288186904958808771943778029266*cutoff_knob->knobValue));
        *x = cutoff_knob->xLoc;
        *y = cutoff_knob->yLoc + cutoff_knob->height + 4;
        return;
    }
    if (spacing_knob->hovering) {
        double value = spacing_knob->knobValue*6 + -3;
        sprintf(text, "Spacing: %.1f", value);
        *x = spacing_knob->xLoc;
        *y = spacing_knob->yLoc + spacing_knob->height + 4;
        return;
    }
    if (resonance_knob->hovering) {
        double value = resonance_knob->knobValue*10 + 0;
        sprintf(text, "Resonance: %.1f", value);
        *x = resonance_knob->xLoc;
        *y = resonance_knob->yLoc + resonance_knob->height + 4;
        return;
    }
    if (kb_cont_amount_knob->hovering) {
        double value = kb_cont_amount_knob->knobValue*10 + 0;
        sprintf(text, "Keyboard Control Amount: %.1f", value);
        *x = kb_cont_amount_knob->xLoc;
        *y = kb_cont_amount_knob->yLoc + kb_cont_amount_knob->height + 4;
        return;
    }
    if (mode_knob->hovering) {
        if (mode_knob->steppedValue == 0) {
            sprintf(text, "Filter Mode: Dual LP");
        }
        if (mode_knob->steppedValue == 1) {
            sprintf(text, "Filter Mode: HP/LP");
        }
        *x = mode_knob->xLoc;
        *y = mode_knob->yLoc + mode_knob->height + 4;
        return;
    }
    if (filter_attack_knob->hovering) {
        sprintf(text, "Filter Attack: %.3f s", pow(10, -3.0 + 4.0*filter_attack_knob->knobValue));
        *x = filter_attack_knob->xLoc;
        *y = filter_attack_knob->yLoc + filter_attack_knob->height + 4;
        return;
    }
    if (filter_decay_knob->hovering) {
        sprintf(text, "Filter Decay: %.3f s", pow(10, -3.0 + 4.0*filter_decay_knob->knobValue));
        *x = filter_decay_knob->xLoc;
        *y = filter_decay_knob->yLoc + filter_decay_knob->height + 4;
        return;
    }
    if (filter_sustain_knob->hovering) {
        double value = filter_sustain_knob->knobValue*10 + 0;
        sprintf(text, "Filter Sustain: %.1f", value);
        *x = filter_sustain_knob->xLoc;
        *y = filter_sustain_knob->yLoc + filter_sustain_knob->height + 4;
        return;
    }
    if (filter_release_knob->hovering) {
        sprintf(text, "Filter Release: %.3f s", pow(10, -3.0 + 4.0*filter_release_knob->knobValue));
        *x = filter_release_knob->xLoc;
        *y = filter_release_knob->yLoc + filter_release_knob->height + 4;
        return;
    }
    if (filter_amount_knob->hovering) {
        double value = filter_amount_knob->knobValue*10 + -5;
        sprintf(text, "Amount to Filter: %.1f", value);
        *x = filter_amount_knob->xLoc;
        *y = filter_amount_knob->yLoc + filter_amount_knob->height + 4;
        return;
    }
    if (volume_attack_knob->hovering) {
        sprintf(text, "Volume Attack: %.3f s", pow(10, -3.0 + 4.0*volume_attack_knob->knobValue));
        *x = volume_attack_knob->xLoc;
        *y = volume_attack_knob->yLoc + volume_attack_knob->height + 4;
        return;
    }
    if (volume_decay_knob->hovering) {
        sprintf(text, "Volume Decay: %.3f s", pow(10, -3.0 + 4.0*volume_decay_knob->knobValue));
        *x = volume_decay_knob->xLoc;
        *y = volume_decay_knob->yLoc + volume_decay_knob->height + 4;
        return;
    }
    if (volume_sustain_knob->hovering) {
        double value = volume_sustain_knob->knobValue*10 + 0;
        sprintf(text, "Volume Sustain: %.1f", value);
        *x = volume_sustain_knob->xLoc;
        *y = volume_sustain_knob->yLoc + volume_sustain_knob->height + 4;
        return;
    }
    if (volume_release_knob->hovering) {
        sprintf(text, "Volume Release: %.3f s", pow(10, -3.0 + 4.0*volume_release_knob->knobValue));
        *x = volume_release_knob->xLoc;
        *y = volume_release_knob->yLoc + volume_release_knob->height + 4;
        return;
    }
    if (master_volume_knob->hovering) {
        double value = master_volume_knob->knobValue*10 + 0;
        sprintf(text, "Master Volume: %.1f", value);
        *x = master_volume_knob->xLoc;
        *y = master_volume_knob->yLoc + master_volume_knob->height + 4;
        return;
    }
    if (mw_pgm_source_popup->hovering) {
        if (mw_pgm_source_popup->selectedItem == 0) {
            sprintf(text, "MW PGM Source: Off");
        }
        if (mw_pgm_source_popup->selectedItem == 1) {
            sprintf(text, "MW PGM Source: Constant");
        }
        if (mw_pgm_source_popup->selectedItem == 2) {
            sprintf(text, "MW PGM Source: -Constant");
        }
        if (mw_pgm_source_popup->selectedItem == 3) {
            sprintf(text, "MW PGM Source: Noise");
        }
        if (mw_pgm_source_popup->selectedItem == 4) {
            sprintf(text, "MW PGM Source: Filt Env");
        }
        if (mw_pgm_source_popup->selectedItem == 5) {
            sprintf(text, "MW PGM Source: -Filt Env");
        }
        if (mw_pgm_source_popup->selectedItem == 6) {
            sprintf(text, "MW PGM Source: S - F. Env");
        }
        if (mw_pgm_source_popup->selectedItem == 7) {
            sprintf(text, "MW PGM Source: F. Env - S");
        }
        if (mw_pgm_source_popup->selectedItem == 8) {
            sprintf(text, "MW PGM Source: Vol Env");
        }
        if (mw_pgm_source_popup->selectedItem == 9) {
            sprintf(text, "MW PGM Source: -Vol Env");
        }
        if (mw_pgm_source_popup->selectedItem == 10) {
            sprintf(text, "MW PGM Source: S - V. Env");
        }
        if (mw_pgm_source_popup->selectedItem == 11) {
            sprintf(text, "MW PGM Source: V. Env - S");
        }
        if (mw_pgm_source_popup->selectedItem == 12) {
            sprintf(text, "MW PGM Source: S+H Filt");
        }
        if (mw_pgm_source_popup->selectedItem == 13) {
            sprintf(text, "MW PGM Source: Osc 1");
        }
        if (mw_pgm_source_popup->selectedItem == 14) {
            sprintf(text, "MW PGM Source: Osc 2");
        }
        *x = mw_pgm_source_popup->xLoc;
        *y = mw_pgm_source_popup->yLoc + mw_pgm_source_popup->height + 20;
        return;
    }
    if (mw_pgm_dest_popup->hovering) {
        if (mw_pgm_dest_popup->selectedItem == 0) {
            sprintf(text, "MW PGM Destination: LFO Rate");
        }
        if (mw_pgm_dest_popup->selectedItem == 1) {
            sprintf(text, "MW PGM Destination: Resonance");
        }
        if (mw_pgm_dest_popup->selectedItem == 2) {
            sprintf(text, "MW PGM Destination: Spacing");
        }
        if (mw_pgm_dest_popup->selectedItem == 3) {
            sprintf(text, "MW PGM Destination: Pan");
        }
        if (mw_pgm_dest_popup->selectedItem == 4) {
            sprintf(text, "MW PGM Destination: Osc 1 Amt");
        }
        if (mw_pgm_dest_popup->selectedItem == 5) {
            sprintf(text, "MW PGM Destination: Osc 2 Amt");
        }
        if (mw_pgm_dest_popup->selectedItem == 6) {
            sprintf(text, "MW PGM Destination: Osc 3 Amt");
        }
        if (mw_pgm_dest_popup->selectedItem == 7) {
            sprintf(text, "MW PGM Destination: Noise Amt");
        }
        if (mw_pgm_dest_popup->selectedItem == 8) {
            sprintf(text, "MW PGM Destination: Master Vol");
        }
        *x = mw_pgm_dest_popup->xLoc;
        *y = mw_pgm_dest_popup->yLoc + mw_pgm_dest_popup->height + 20;
        return;
    }
    if (mw_pgm_shaping_popup->hovering) {
        if (mw_pgm_shaping_popup->selectedItem == 0) {
            sprintf(text, "MW PGM Shaping: Off");
        }
        if (mw_pgm_shaping_popup->selectedItem == 1) {
            sprintf(text, "MW PGM Shaping: Constant");
        }
        if (mw_pgm_shaping_popup->selectedItem == 2) {
            sprintf(text, "MW PGM Shaping: PW");
        }
        if (mw_pgm_shaping_popup->selectedItem == 3) {
            sprintf(text, "MW PGM Shaping: MW");
        }
        if (mw_pgm_shaping_popup->selectedItem == 4) {
            sprintf(text, "MW PGM Shaping: Note");
        }
        if (mw_pgm_shaping_popup->selectedItem == 5) {
            sprintf(text, "MW PGM Shaping: LFO Rate");
        }
        if (mw_pgm_shaping_popup->selectedItem == 6) {
            sprintf(text, "MW PGM Shaping: Glide");
        }
        if (mw_pgm_shaping_popup->selectedItem == 7) {
            sprintf(text, "MW PGM Shaping: MW Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 8) {
            sprintf(text, "MW PGM Shaping: On Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 9) {
            sprintf(text, "MW PGM Shaping: On Bus");
        }
        if (mw_pgm_shaping_popup->selectedItem == 10) {
            sprintf(text, "MW PGM Shaping: 1 Octave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 11) {
            sprintf(text, "MW PGM Shaping: 1 Wave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 12) {
            sprintf(text, "MW PGM Shaping: 2 Freq");
        }
        if (mw_pgm_shaping_popup->selectedItem == 13) {
            sprintf(text, "MW PGM Shaping: 2 Octave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 14) {
            sprintf(text, "MW PGM Shaping: 2 Wave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 15) {
            sprintf(text, "MW PGM Shaping: 3 Freq");
        }
        if (mw_pgm_shaping_popup->selectedItem == 16) {
            sprintf(text, "MW PGM Shaping: 3 Octave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 17) {
            sprintf(text, "MW PGM Shaping: 3 Wave");
        }
        if (mw_pgm_shaping_popup->selectedItem == 18) {
            sprintf(text, "MW PGM Shaping: Osc 1 Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 19) {
            sprintf(text, "MW PGM Shaping: Osc 2 Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 20) {
            sprintf(text, "MW PGM Shaping: Osc 3 Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 21) {
            sprintf(text, "MW PGM Shaping: Noise Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 22) {
            sprintf(text, "MW PGM Shaping: Cutoff");
        }
        if (mw_pgm_shaping_popup->selectedItem == 23) {
            sprintf(text, "MW PGM Shaping: Spacing");
        }
        if (mw_pgm_shaping_popup->selectedItem == 24) {
            sprintf(text, "MW PGM Shaping: Resonance");
        }
        if (mw_pgm_shaping_popup->selectedItem == 25) {
            sprintf(text, "MW PGM Shaping: KB Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 26) {
            sprintf(text, "MW PGM Shaping: Filt Att");
        }
        if (mw_pgm_shaping_popup->selectedItem == 27) {
            sprintf(text, "MW PGM Shaping: Filt Dec");
        }
        if (mw_pgm_shaping_popup->selectedItem == 28) {
            sprintf(text, "MW PGM Shaping: Filt Sus");
        }
        if (mw_pgm_shaping_popup->selectedItem == 29) {
            sprintf(text, "MW PGM Shaping: Filt Rel");
        }
        if (mw_pgm_shaping_popup->selectedItem == 30) {
            sprintf(text, "MW PGM Shaping: Filt Amt");
        }
        if (mw_pgm_shaping_popup->selectedItem == 31) {
            sprintf(text, "MW PGM Shaping: Vol Att");
        }
        if (mw_pgm_shaping_popup->selectedItem == 32) {
            sprintf(text, "MW PGM Shaping: Vol Dec");
        }
        if (mw_pgm_shaping_popup->selectedItem == 33) {
            sprintf(text, "MW PGM Shaping: Vol Sus");
        }
        if (mw_pgm_shaping_popup->selectedItem == 34) {
            sprintf(text, "MW PGM Shaping: Vol Rel");
        }
        if (mw_pgm_shaping_popup->selectedItem == 35) {
            sprintf(text, "MW PGM Shaping: Master Vol");
        }
        *x = mw_pgm_shaping_popup->xLoc;
        *y = mw_pgm_shaping_popup->yLoc + mw_pgm_shaping_popup->height + 20;
        return;
    }
    if (on_pgm_source_popup->hovering) {
        if (on_pgm_source_popup->selectedItem == 0) {
            sprintf(text, "On PGM Source: Off");
        }
        if (on_pgm_source_popup->selectedItem == 1) {
            sprintf(text, "On PGM Source: Constant");
        }
        if (on_pgm_source_popup->selectedItem == 2) {
            sprintf(text, "On PGM Source: -Constant");
        }
        if (on_pgm_source_popup->selectedItem == 3) {
            sprintf(text, "On PGM Source: Noise");
        }
        if (on_pgm_source_popup->selectedItem == 4) {
            sprintf(text, "On PGM Source: Filt Env");
        }
        if (on_pgm_source_popup->selectedItem == 5) {
            sprintf(text, "On PGM Source: -Filt Env");
        }
        if (on_pgm_source_popup->selectedItem == 6) {
            sprintf(text, "On PGM Source: S - F. Env");
        }
        if (on_pgm_source_popup->selectedItem == 7) {
            sprintf(text, "On PGM Source: F. Env - S");
        }
        if (on_pgm_source_popup->selectedItem == 8) {
            sprintf(text, "On PGM Source: Vol Env");
        }
        if (on_pgm_source_popup->selectedItem == 9) {
            sprintf(text, "On PGM Source: -Vol Env");
        }
        if (on_pgm_source_popup->selectedItem == 10) {
            sprintf(text, "On PGM Source: S - V. Env");
        }
        if (on_pgm_source_popup->selectedItem == 11) {
            sprintf(text, "On PGM Source: V. Env - S");
        }
        if (on_pgm_source_popup->selectedItem == 12) {
            sprintf(text, "On PGM Source: S+H Filt");
        }
        if (on_pgm_source_popup->selectedItem == 13) {
            sprintf(text, "On PGM Source: Osc 1");
        }
        if (on_pgm_source_popup->selectedItem == 14) {
            sprintf(text, "On PGM Source: Osc 2");
        }
        *x = on_pgm_source_popup->xLoc;
        *y = on_pgm_source_popup->yLoc + on_pgm_source_popup->height + 20;
        return;
    }
    if (on_pgm_dest_popup->hovering) {
        if (on_pgm_dest_popup->selectedItem == 0) {
            sprintf(text, "On PGM Destination: LFO Rate");
        }
        if (on_pgm_dest_popup->selectedItem == 1) {
            sprintf(text, "On PGM Destination: Resonance");
        }
        if (on_pgm_dest_popup->selectedItem == 2) {
            sprintf(text, "On PGM Destination: Spacing");
        }
        if (on_pgm_dest_popup->selectedItem == 3) {
            sprintf(text, "On PGM Destination: Pan");
        }
        if (on_pgm_dest_popup->selectedItem == 4) {
            sprintf(text, "On PGM Destination: Osc 1 Amt");
        }
        if (on_pgm_dest_popup->selectedItem == 5) {
            sprintf(text, "On PGM Destination: Osc 2 Amt");
        }
        if (on_pgm_dest_popup->selectedItem == 6) {
            sprintf(text, "On PGM Destination: Osc 3 Amt");
        }
        if (on_pgm_dest_popup->selectedItem == 7) {
            sprintf(text, "On PGM Destination: Noise Amt");
        }
        if (on_pgm_dest_popup->selectedItem == 8) {
            sprintf(text, "On PGM Destination: Master Vol");
        }
        *x = on_pgm_dest_popup->xLoc;
        *y = on_pgm_dest_popup->yLoc + on_pgm_dest_popup->height + 20;
        return;
    }
    if (on_pgm_shaping_popup->hovering) {
        if (on_pgm_shaping_popup->selectedItem == 0) {
            sprintf(text, "On PGM Shaping: Off");
        }
        if (on_pgm_shaping_popup->selectedItem == 1) {
            sprintf(text, "On PGM Shaping: Constant");
        }
        if (on_pgm_shaping_popup->selectedItem == 2) {
            sprintf(text, "On PGM Shaping: PW");
        }
        if (on_pgm_shaping_popup->selectedItem == 3) {
            sprintf(text, "On PGM Shaping: MW");
        }
        if (on_pgm_shaping_popup->selectedItem == 4) {
            sprintf(text, "On PGM Shaping: Note");
        }
        if (on_pgm_shaping_popup->selectedItem == 5) {
            sprintf(text, "On PGM Shaping: LFO Rate");
        }
        if (on_pgm_shaping_popup->selectedItem == 6) {
            sprintf(text, "On PGM Shaping: Glide");
        }
        if (on_pgm_shaping_popup->selectedItem == 7) {
            sprintf(text, "On PGM Shaping: MW Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 8) {
            sprintf(text, "On PGM Shaping: MW Bus");
        }
        if (on_pgm_shaping_popup->selectedItem == 9) {
            sprintf(text, "On PGM Shaping: On Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 10) {
            sprintf(text, "On PGM Shaping: 1 Octave");
        }
        if (on_pgm_shaping_popup->selectedItem == 11) {
            sprintf(text, "On PGM Shaping: 1 Wave");
        }
        if (on_pgm_shaping_popup->selectedItem == 12) {
            sprintf(text, "On PGM Shaping: 2 Freq");
        }
        if (on_pgm_shaping_popup->selectedItem == 13) {
            sprintf(text, "On PGM Shaping: 2 Octave");
        }
        if (on_pgm_shaping_popup->selectedItem == 14) {
            sprintf(text, "On PGM Shaping: 2 Wave");
        }
        if (on_pgm_shaping_popup->selectedItem == 15) {
            sprintf(text, "On PGM Shaping: 3 Freq");
        }
        if (on_pgm_shaping_popup->selectedItem == 16) {
            sprintf(text, "On PGM Shaping: 3 Octave");
        }
        if (on_pgm_shaping_popup->selectedItem == 17) {
            sprintf(text, "On PGM Shaping: 3 Wave");
        }
        if (on_pgm_shaping_popup->selectedItem == 18) {
            sprintf(text, "On PGM Shaping: Osc 1 Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 19) {
            sprintf(text, "On PGM Shaping: Osc 2 Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 20) {
            sprintf(text, "On PGM Shaping: Osc 3 Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 21) {
            sprintf(text, "On PGM Shaping: Noise Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 22) {
            sprintf(text, "On PGM Shaping: Cutoff");
        }
        if (on_pgm_shaping_popup->selectedItem == 23) {
            sprintf(text, "On PGM Shaping: Spacing");
        }
        if (on_pgm_shaping_popup->selectedItem == 24) {
            sprintf(text, "On PGM Shaping: Resonance");
        }
        if (on_pgm_shaping_popup->selectedItem == 25) {
            sprintf(text, "On PGM Shaping: KB Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 26) {
            sprintf(text, "On PGM Shaping: Filt Att");
        }
        if (on_pgm_shaping_popup->selectedItem == 27) {
            sprintf(text, "On PGM Shaping: Filt Dec");
        }
        if (on_pgm_shaping_popup->selectedItem == 28) {
            sprintf(text, "On PGM Shaping: Filt Sus");
        }
        if (on_pgm_shaping_popup->selectedItem == 29) {
            sprintf(text, "On PGM Shaping: Filt Rel");
        }
        if (on_pgm_shaping_popup->selectedItem == 30) {
            sprintf(text, "On PGM Shaping: Filt Amt");
        }
        if (on_pgm_shaping_popup->selectedItem == 31) {
            sprintf(text, "On PGM Shaping: Vol Att");
        }
        if (on_pgm_shaping_popup->selectedItem == 32) {
            sprintf(text, "On PGM Shaping: Vol Dec");
        }
        if (on_pgm_shaping_popup->selectedItem == 33) {
            sprintf(text, "On PGM Shaping: Vol Sus");
        }
        if (on_pgm_shaping_popup->selectedItem == 34) {
            sprintf(text, "On PGM Shaping: Vol Rel");
        }
        if (on_pgm_shaping_popup->selectedItem == 35) {
            sprintf(text, "On PGM Shaping: Master Vol");
        }
        *x = on_pgm_shaping_popup->xLoc;
        *y = on_pgm_shaping_popup->yLoc + on_pgm_shaping_popup->height + 20;
        return;
    }
    if (lp_poles_popup->hovering) {
        if (lp_poles_popup->selectedItem == 0) {
            sprintf(text, "Low Pass Poles: 1");
        }
        if (lp_poles_popup->selectedItem == 1) {
            sprintf(text, "Low Pass Poles: 2");
        }
        if (lp_poles_popup->selectedItem == 2) {
            sprintf(text, "Low Pass Poles: 3");
        }
        if (lp_poles_popup->selectedItem == 3) {
            sprintf(text, "Low Pass Poles: 4");
        }
        *x = lp_poles_popup->xLoc;
        *y = lp_poles_popup->yLoc + lp_poles_popup->height + 20;
        return;
    }
    if (hp_poles_popup->hovering) {
        if (hp_poles_popup->selectedItem == 0) {
            sprintf(text, "High Pass Poles: 1");
        }
        if (hp_poles_popup->selectedItem == 1) {
            sprintf(text, "High Pass Poles: 2");
        }
        if (hp_poles_popup->selectedItem == 2) {
            sprintf(text, "High Pass Poles: 3");
        }
        if (hp_poles_popup->selectedItem == 3) {
            sprintf(text, "High Pass Poles: 4");
        }
        *x = hp_poles_popup->xLoc;
        *y = hp_poles_popup->yLoc + hp_poles_popup->height + 20;
        return;
    }
    if (filter_circuit_popup->hovering) {
        if (filter_circuit_popup->selectedItem == 0) {
            sprintf(text, "Filter Circuit: Standard");
        }
        if (filter_circuit_popup->selectedItem == 1) {
            sprintf(text, "Filter Circuit: HQ");
        }
        if (filter_circuit_popup->selectedItem == 2) {
            sprintf(text, "Filter Circuit: Bypass");
        }
        if (filter_circuit_popup->selectedItem == 3) {
            sprintf(text, "Filter Circuit: Drive I");
        }
        if (filter_circuit_popup->selectedItem == 4) {
            sprintf(text, "Filter Circuit: Drive II");
        }
        if (filter_circuit_popup->selectedItem == 5) {
            sprintf(text, "Filter Circuit: Drive III");
        }
        *x = filter_circuit_popup->xLoc;
        *y = filter_circuit_popup->yLoc + filter_circuit_popup->height + 20;
        return;
    }
    if (noise_circuit_popup->hovering) {
        if (noise_circuit_popup->selectedItem == 0) {
            sprintf(text, "Noise Circuit: Classic");
        }
        if (noise_circuit_popup->selectedItem == 1) {
            sprintf(text, "Noise Circuit: White");
        }
        if (noise_circuit_popup->selectedItem == 2) {
            sprintf(text, "Noise Circuit: Pink");
        }
        *x = noise_circuit_popup->xLoc;
        *y = noise_circuit_popup->yLoc + noise_circuit_popup->height + 20;
        return;
    }
    if (gate_popup->hovering) {
        if (gate_popup->selectedItem == 0) {
            sprintf(text, "Gate Source: Legato");
        }
        if (gate_popup->selectedItem == 1) {
            sprintf(text, "Gate Source: On");
        }
        if (gate_popup->selectedItem == 2) {
            sprintf(text, "Gate Source: Retrigger");
        }
        *x = gate_popup->xLoc;
        *y = gate_popup->yLoc + gate_popup->height + 20;
        return;
    }
    if (kb_mode_popup->hovering) {
        if (kb_mode_popup->selectedItem == 0) {
            sprintf(text, "Keyboard Mode: Last");
        }
        if (kb_mode_popup->selectedItem == 1) {
            sprintf(text, "Keyboard Mode: Lowest");
        }
        if (kb_mode_popup->selectedItem == 2) {
            sprintf(text, "Keyboard Mode: Highest");
        }
        if (kb_mode_popup->selectedItem == 3) {
            sprintf(text, "Keyboard Mode: Single");
        }
        *x = kb_mode_popup->xLoc;
        *y = kb_mode_popup->yLoc + kb_mode_popup->height + 20;
        return;
    }
    if (osc2_freq_sensitivity_knob->hovering) {
        if (osc2_freq_sensitivity_knob->steppedValue == 0) {
            sprintf(text, "Osc 2 Frequency Mode: Normal");
        }
        if (osc2_freq_sensitivity_knob->steppedValue == 1) {
            sprintf(text, "Osc 2 Frequency Mode: Fine");
        }
        if (osc2_freq_sensitivity_knob->steppedValue == 2) {
            sprintf(text, "Osc 2 Frequency Mode: Semitones");
        }
        *x = osc2_freq_sensitivity_knob->xLoc;
        *y = osc2_freq_sensitivity_knob->yLoc + osc2_freq_sensitivity_knob->height + 4;
        return;
    }
    if (osc3_freq_sensitivity_knob->hovering) {
        if (osc3_freq_sensitivity_knob->steppedValue == 0) {
            sprintf(text, "Osc 3 Frequency Mode: Normal");
        }
        if (osc3_freq_sensitivity_knob->steppedValue == 1) {
            sprintf(text, "Osc 3 Frequency Mode: Fine");
        }
        if (osc3_freq_sensitivity_knob->steppedValue == 2) {
            sprintf(text, "Osc 3 Frequency Mode: Semitones");
        }
        *x = osc3_freq_sensitivity_knob->xLoc;
        *y = osc3_freq_sensitivity_knob->yLoc + osc3_freq_sensitivity_knob->height + 4;
        return;
    }
    if (release_on_knob->hovering) {
        if (release_on_knob->steppedValue == 0) {
            sprintf(text, "Release On: Off");
        }
        if (release_on_knob->steppedValue == 1) {
            sprintf(text, "Release On: On");
        }
        *x = release_on_knob->xLoc;
        *y = release_on_knob->yLoc + release_on_knob->height + 4;
        return;
    }
}

void editor_t::leftMouseDown(void) {
    if (pitch_range_popup->active) {
        ((VstXSynth*)effect)->endEdit(PITCH_RANGE);
        pitch_range_popup->active = false;
    }
    pitch_range_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (pitch_range_popup->active) {
        ((VstXSynth*)effect)->beginEdit(PITCH_RANGE);
    }
    pitch_bend_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (pitch_bend_knob->active) {
        ((VstXSynth*)effect)->beginEdit(PITCH_BEND);
    }
    mod_wheel_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mod_wheel_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MOD_WHEEL);
    }
    if (lfo_sync_knob->steppedValue == 0) {
        lfo_rate_normal_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (lfo_sync_knob->steppedValue == 1) {
        lfo_rate_normal_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (lfo_sync_knob->steppedValue == 2) {
        lfo_rate_normal_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (lfo_rate_normal_knob->active) {
        ((VstXSynth*)effect)->beginEdit(LFO_RATE_NORMAL);
    }
    if (lfo_sync_knob->steppedValue == 3) {
        lfo_rate_synced_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (lfo_rate_synced_knob->active) {
        ((VstXSynth*)effect)->beginEdit(LFO_RATE_SYNCED);
    }
    lfo_sync_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (lfo_sync_knob->active) {
        ((VstXSynth*)effect)->beginEdit(LFO_SYNC);
    }
    fine_tune_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (fine_tune_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FINE_TUNE);
    }
    glide_rate_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (glide_rate_knob->active) {
        ((VstXSynth*)effect)->beginEdit(GLIDE_RATE);
    }
    mw_source_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mw_source_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MW_SOURCE);
    }
    mw_destination_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mw_destination_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MW_DESTINATION);
    }
    mw_shaping_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mw_shaping_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MW_SHAPING);
    }
    mw_amount_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mw_amount_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MW_AMOUNT);
    }
    on_source_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (on_source_knob->active) {
        ((VstXSynth*)effect)->beginEdit(ON_SOURCE);
    }
    on_destination_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (on_destination_knob->active) {
        ((VstXSynth*)effect)->beginEdit(ON_DESTINATION);
    }
    on_shaping_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (on_shaping_knob->active) {
        ((VstXSynth*)effect)->beginEdit(ON_SHAPING);
    }
    on_amount_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (on_amount_knob->active) {
        ((VstXSynth*)effect)->beginEdit(ON_AMOUNT);
    }
    osc1_octave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc1_octave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC1_OCTAVE);
    }
    osc1_wave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc1_wave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC1_WAVE);
    }
    one_two_sync_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (one_two_sync_knob->active) {
        ((VstXSynth*)effect)->beginEdit(ONE_TWO_SYNC);
    }
    if (osc2_freq_sensitivity_knob->steppedValue == 0) {
        osc2_freq_normal_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc2_freq_normal_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_FREQ_NORMAL);
    }
    if (osc2_freq_sensitivity_knob->steppedValue == 1) {
        osc2_freq_sensitive_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc2_freq_sensitive_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_FREQ_SENSITIVE);
    }
    if (osc2_freq_sensitivity_knob->steppedValue == 2) {
        osc2_freq_semitones_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc2_freq_semitones_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_FREQ_SEMITONES);
    }
    osc2_octave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc2_octave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_OCTAVE);
    }
    osc2_wave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc2_wave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_WAVE);
    }
    if (osc3_freq_sensitivity_knob->steppedValue == 0) {
        osc3_freq_normal_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc3_freq_normal_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_FREQ_NORMAL);
    }
    if (osc3_freq_sensitivity_knob->steppedValue == 1) {
        osc3_freq_sensitive_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc3_freq_sensitive_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_FREQ_SENSITIVE);
    }
    if (osc3_freq_sensitivity_knob->steppedValue == 2) {
        osc3_freq_semitones_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    }
    if (osc3_freq_semitones_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_FREQ_SEMITONES);
    }
    osc3_octave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc3_octave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_OCTAVE);
    }
    osc3_wave_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc3_wave_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_WAVE);
    }
    three_one_fm_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (three_one_fm_knob->active) {
        ((VstXSynth*)effect)->beginEdit(THREE_ONE_FM);
    }
    three_kb_control_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (three_kb_control_knob->active) {
        ((VstXSynth*)effect)->beginEdit(THREE_KB_CONTROL);
    }
    three_frequency_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (three_frequency_knob->active) {
        ((VstXSynth*)effect)->beginEdit(THREE_FREQUENCY);
    }
    osc1_mix_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc1_mix_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC1_MIX);
    }
    osc1_on_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc1_on_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC1_ON);
    }
    osc2_mix_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc2_mix_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_MIX);
    }
    osc2_on_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc2_on_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_ON);
    }
    osc3_mix_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc3_mix_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_MIX);
    }
    osc3_on_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc3_on_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_ON);
    }
    noise_mix_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (noise_mix_knob->active) {
        ((VstXSynth*)effect)->beginEdit(NOISE_MIX);
    }
    noise_on_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (noise_on_knob->active) {
        ((VstXSynth*)effect)->beginEdit(NOISE_ON);
    }
    cutoff_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (cutoff_knob->active) {
        ((VstXSynth*)effect)->beginEdit(CUTOFF);
    }
    spacing_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (spacing_knob->active) {
        ((VstXSynth*)effect)->beginEdit(SPACING);
    }
    resonance_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (resonance_knob->active) {
        ((VstXSynth*)effect)->beginEdit(RESONANCE);
    }
    kb_cont_amount_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (kb_cont_amount_knob->active) {
        ((VstXSynth*)effect)->beginEdit(KB_CONT_AMOUNT);
    }
    mode_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (mode_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MODE);
    }
    filter_attack_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (filter_attack_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_ATTACK);
    }
    filter_decay_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (filter_decay_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_DECAY);
    }
    filter_sustain_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (filter_sustain_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_SUSTAIN);
    }
    filter_release_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (filter_release_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_RELEASE);
    }
    filter_amount_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (filter_amount_knob->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_AMOUNT);
    }
    volume_attack_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (volume_attack_knob->active) {
        ((VstXSynth*)effect)->beginEdit(VOLUME_ATTACK);
    }
    volume_decay_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (volume_decay_knob->active) {
        ((VstXSynth*)effect)->beginEdit(VOLUME_DECAY);
    }
    volume_sustain_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (volume_sustain_knob->active) {
        ((VstXSynth*)effect)->beginEdit(VOLUME_SUSTAIN);
    }
    volume_release_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (volume_release_knob->active) {
        ((VstXSynth*)effect)->beginEdit(VOLUME_RELEASE);
    }
    master_volume_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (master_volume_knob->active) {
        ((VstXSynth*)effect)->beginEdit(MASTER_VOLUME);
    }
    if (mw_pgm_source_popup->active) {
        ((VstXSynth*)effect)->endEdit(MW_PGM_SOURCE);
        mw_pgm_source_popup->active = false;
    }
    mw_pgm_source_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (mw_pgm_source_popup->active) {
        ((VstXSynth*)effect)->beginEdit(MW_PGM_SOURCE);
    }
    if (mw_pgm_dest_popup->active) {
        ((VstXSynth*)effect)->endEdit(MW_PGM_DEST);
        mw_pgm_dest_popup->active = false;
    }
    mw_pgm_dest_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (mw_pgm_dest_popup->active) {
        ((VstXSynth*)effect)->beginEdit(MW_PGM_DEST);
    }
    if (mw_pgm_shaping_popup->active) {
        ((VstXSynth*)effect)->endEdit(MW_PGM_SHAPING);
        mw_pgm_shaping_popup->active = false;
    }
    mw_pgm_shaping_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (mw_pgm_shaping_popup->active) {
        ((VstXSynth*)effect)->beginEdit(MW_PGM_SHAPING);
    }
    if (on_pgm_source_popup->active) {
        ((VstXSynth*)effect)->endEdit(ON_PGM_SOURCE);
        on_pgm_source_popup->active = false;
    }
    on_pgm_source_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (on_pgm_source_popup->active) {
        ((VstXSynth*)effect)->beginEdit(ON_PGM_SOURCE);
    }
    if (on_pgm_dest_popup->active) {
        ((VstXSynth*)effect)->endEdit(ON_PGM_DEST);
        on_pgm_dest_popup->active = false;
    }
    on_pgm_dest_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (on_pgm_dest_popup->active) {
        ((VstXSynth*)effect)->beginEdit(ON_PGM_DEST);
    }
    if (on_pgm_shaping_popup->active) {
        ((VstXSynth*)effect)->endEdit(ON_PGM_SHAPING);
        on_pgm_shaping_popup->active = false;
    }
    on_pgm_shaping_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (on_pgm_shaping_popup->active) {
        ((VstXSynth*)effect)->beginEdit(ON_PGM_SHAPING);
    }
    if (lp_poles_popup->active) {
        ((VstXSynth*)effect)->endEdit(LP_POLES);
        lp_poles_popup->active = false;
    }
    lp_poles_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (lp_poles_popup->active) {
        ((VstXSynth*)effect)->beginEdit(LP_POLES);
    }
    if (hp_poles_popup->active) {
        ((VstXSynth*)effect)->endEdit(HP_POLES);
        hp_poles_popup->active = false;
    }
    hp_poles_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (hp_poles_popup->active) {
        ((VstXSynth*)effect)->beginEdit(HP_POLES);
    }
    if (filter_circuit_popup->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_CIRCUIT);
        filter_circuit_popup->active = false;
    }
    filter_circuit_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (filter_circuit_popup->active) {
        ((VstXSynth*)effect)->beginEdit(FILTER_CIRCUIT);
    }
    if (noise_circuit_popup->active) {
        ((VstXSynth*)effect)->endEdit(NOISE_CIRCUIT);
        noise_circuit_popup->active = false;
    }
    noise_circuit_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (noise_circuit_popup->active) {
        ((VstXSynth*)effect)->beginEdit(NOISE_CIRCUIT);
    }
    if (gate_popup->active) {
        ((VstXSynth*)effect)->endEdit(GATE);
        gate_popup->active = false;
    }
    gate_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (gate_popup->active) {
        ((VstXSynth*)effect)->beginEdit(GATE);
    }
    if (kb_mode_popup->active) {
        ((VstXSynth*)effect)->endEdit(KB_MODE);
        kb_mode_popup->active = false;
    }
    kb_mode_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);
    if (kb_mode_popup->active) {
        ((VstXSynth*)effect)->beginEdit(KB_MODE);
    }
    osc2_freq_sensitivity_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc2_freq_sensitivity_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC2_FREQ_SENSITIVITY);
    }
    osc3_freq_sensitivity_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (osc3_freq_sensitivity_knob->active) {
        ((VstXSynth*)effect)->beginEdit(OSC3_FREQ_SENSITIVITY);
    }
    release_on_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);
    if (release_on_knob->active) {
        ((VstXSynth*)effect)->beginEdit(RELEASE_ON);
    }
}

void editor_t::rightMouseDown(void) {
    bool showMenu = false;
    showMenu |= pitch_range_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= pitch_bend_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mod_wheel_knob->hitLearn(myMouseDownX, myMouseDownY);
    if (lfo_sync_knob->steppedValue == 0) {
        showMenu |= lfo_rate_normal_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (lfo_sync_knob->steppedValue == 1) {
        showMenu |= lfo_rate_normal_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (lfo_sync_knob->steppedValue == 2) {
        showMenu |= lfo_rate_normal_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (lfo_sync_knob->steppedValue == 3) {
        showMenu |= lfo_rate_synced_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    showMenu |= lfo_sync_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= fine_tune_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= glide_rate_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_source_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_destination_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_shaping_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_amount_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_source_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_destination_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_shaping_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_amount_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc1_octave_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc1_wave_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= one_two_sync_knob->hitLearn(myMouseDownX, myMouseDownY);
    if (osc2_freq_sensitivity_knob->steppedValue == 0) {
        showMenu |= osc2_freq_normal_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (osc2_freq_sensitivity_knob->steppedValue == 1) {
        showMenu |= osc2_freq_sensitive_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (osc2_freq_sensitivity_knob->steppedValue == 2) {
        showMenu |= osc2_freq_semitones_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    showMenu |= osc2_octave_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc2_wave_knob->hitLearn(myMouseDownX, myMouseDownY);
    if (osc3_freq_sensitivity_knob->steppedValue == 0) {
        showMenu |= osc3_freq_normal_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (osc3_freq_sensitivity_knob->steppedValue == 1) {
        showMenu |= osc3_freq_sensitive_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    if (osc3_freq_sensitivity_knob->steppedValue == 2) {
        showMenu |= osc3_freq_semitones_knob->hitLearn(myMouseDownX, myMouseDownY);
    }
    showMenu |= osc3_octave_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc3_wave_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= three_one_fm_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= three_kb_control_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= three_frequency_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc1_mix_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc1_on_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc2_mix_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc2_on_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc3_mix_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc3_on_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= noise_mix_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= noise_on_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= cutoff_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= spacing_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= resonance_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= kb_cont_amount_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mode_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_attack_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_decay_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_sustain_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_release_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_amount_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= volume_attack_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= volume_decay_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= volume_sustain_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= volume_release_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= master_volume_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_pgm_source_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_pgm_dest_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= mw_pgm_shaping_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_pgm_source_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_pgm_dest_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= on_pgm_shaping_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= lp_poles_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= hp_poles_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= filter_circuit_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= noise_circuit_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= gate_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= kb_mode_popup->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc2_freq_sensitivity_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= osc3_freq_sensitivity_knob->hitLearn(myMouseDownX, myMouseDownY);
    showMenu |= release_on_knob->hitLearn(myMouseDownX, myMouseDownY);
    if (showMenu) {
        popupMIDILearnMenu();
    }
}

void editor_t::mouseUp(void) {
    if (pitch_bend_knob->active) {
        pitch_bend_knob->knobValue = 0.5;
        ((VstXSynth*)effect)->setParameterAutomated(PITCH_BEND, pitch_bend_knob->knobValue);
    }
    if (pitch_bend_knob->active) {
        ((VstXSynth*)effect)->endEdit(PITCH_BEND);
    }
    pitch_bend_knob->active = false;
    if (mod_wheel_knob->active) {
        ((VstXSynth*)effect)->endEdit(MOD_WHEEL);
    }
    mod_wheel_knob->active = false;
    if (lfo_rate_normal_knob->active) {
        ((VstXSynth*)effect)->endEdit(LFO_RATE_NORMAL);
    }
    lfo_rate_normal_knob->active = false;
    if (lfo_rate_synced_knob->active) {
        ((VstXSynth*)effect)->endEdit(LFO_RATE_SYNCED);
    }
    lfo_rate_synced_knob->active = false;
    if (lfo_sync_knob->active) {
        ((VstXSynth*)effect)->endEdit(LFO_SYNC);
    }
    lfo_sync_knob->active = false;
    if (fine_tune_knob->active) {
        ((VstXSynth*)effect)->endEdit(FINE_TUNE);
    }
    fine_tune_knob->active = false;
    if (glide_rate_knob->active) {
        ((VstXSynth*)effect)->endEdit(GLIDE_RATE);
    }
    glide_rate_knob->active = false;
    if (mw_source_knob->active) {
        ((VstXSynth*)effect)->endEdit(MW_SOURCE);
    }
    mw_source_knob->active = false;
    if (mw_destination_knob->active) {
        ((VstXSynth*)effect)->endEdit(MW_DESTINATION);
    }
    mw_destination_knob->active = false;
    if (mw_shaping_knob->active) {
        ((VstXSynth*)effect)->endEdit(MW_SHAPING);
    }
    mw_shaping_knob->active = false;
    if (mw_amount_knob->active) {
        ((VstXSynth*)effect)->endEdit(MW_AMOUNT);
    }
    mw_amount_knob->active = false;
    if (on_source_knob->active) {
        ((VstXSynth*)effect)->endEdit(ON_SOURCE);
    }
    on_source_knob->active = false;
    if (on_destination_knob->active) {
        ((VstXSynth*)effect)->endEdit(ON_DESTINATION);
    }
    on_destination_knob->active = false;
    if (on_shaping_knob->active) {
        ((VstXSynth*)effect)->endEdit(ON_SHAPING);
    }
    on_shaping_knob->active = false;
    if (on_amount_knob->active) {
        ((VstXSynth*)effect)->endEdit(ON_AMOUNT);
    }
    on_amount_knob->active = false;
    if (osc1_octave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC1_OCTAVE);
    }
    osc1_octave_knob->active = false;
    if (osc1_wave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC1_WAVE);
    }
    osc1_wave_knob->active = false;
    if (one_two_sync_knob->active) {
        ((VstXSynth*)effect)->endEdit(ONE_TWO_SYNC);
    }
    one_two_sync_knob->active = false;
    if (osc2_freq_normal_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_FREQ_NORMAL);
    }
    osc2_freq_normal_knob->active = false;
    if (osc2_freq_sensitive_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_FREQ_SENSITIVE);
    }
    osc2_freq_sensitive_knob->active = false;
    if (osc2_freq_semitones_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_FREQ_SEMITONES);
    }
    osc2_freq_semitones_knob->active = false;
    if (osc2_octave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_OCTAVE);
    }
    osc2_octave_knob->active = false;
    if (osc2_wave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_WAVE);
    }
    osc2_wave_knob->active = false;
    if (osc3_freq_normal_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_FREQ_NORMAL);
    }
    osc3_freq_normal_knob->active = false;
    if (osc3_freq_sensitive_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_FREQ_SENSITIVE);
    }
    osc3_freq_sensitive_knob->active = false;
    if (osc3_freq_semitones_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_FREQ_SEMITONES);
    }
    osc3_freq_semitones_knob->active = false;
    if (osc3_octave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_OCTAVE);
    }
    osc3_octave_knob->active = false;
    if (osc3_wave_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_WAVE);
    }
    osc3_wave_knob->active = false;
    if (three_one_fm_knob->active) {
        ((VstXSynth*)effect)->endEdit(THREE_ONE_FM);
    }
    three_one_fm_knob->active = false;
    if (three_kb_control_knob->active) {
        ((VstXSynth*)effect)->endEdit(THREE_KB_CONTROL);
    }
    three_kb_control_knob->active = false;
    if (three_frequency_knob->active) {
        ((VstXSynth*)effect)->endEdit(THREE_FREQUENCY);
    }
    three_frequency_knob->active = false;
    if (osc1_mix_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC1_MIX);
    }
    osc1_mix_knob->active = false;
    if (osc1_on_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC1_ON);
    }
    osc1_on_knob->active = false;
    if (osc2_mix_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_MIX);
    }
    osc2_mix_knob->active = false;
    if (osc2_on_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_ON);
    }
    osc2_on_knob->active = false;
    if (osc3_mix_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_MIX);
    }
    osc3_mix_knob->active = false;
    if (osc3_on_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_ON);
    }
    osc3_on_knob->active = false;
    if (noise_mix_knob->active) {
        ((VstXSynth*)effect)->endEdit(NOISE_MIX);
    }
    noise_mix_knob->active = false;
    if (noise_on_knob->active) {
        ((VstXSynth*)effect)->endEdit(NOISE_ON);
    }
    noise_on_knob->active = false;
    if (cutoff_knob->active) {
        ((VstXSynth*)effect)->endEdit(CUTOFF);
    }
    cutoff_knob->active = false;
    if (spacing_knob->active) {
        ((VstXSynth*)effect)->endEdit(SPACING);
    }
    spacing_knob->active = false;
    if (resonance_knob->active) {
        ((VstXSynth*)effect)->endEdit(RESONANCE);
    }
    resonance_knob->active = false;
    if (kb_cont_amount_knob->active) {
        ((VstXSynth*)effect)->endEdit(KB_CONT_AMOUNT);
    }
    kb_cont_amount_knob->active = false;
    if (mode_knob->active) {
        ((VstXSynth*)effect)->endEdit(MODE);
    }
    mode_knob->active = false;
    if (filter_attack_knob->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_ATTACK);
    }
    filter_attack_knob->active = false;
    if (filter_decay_knob->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_DECAY);
    }
    filter_decay_knob->active = false;
    if (filter_sustain_knob->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_SUSTAIN);
    }
    filter_sustain_knob->active = false;
    if (filter_release_knob->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_RELEASE);
    }
    filter_release_knob->active = false;
    if (filter_amount_knob->active) {
        ((VstXSynth*)effect)->endEdit(FILTER_AMOUNT);
    }
    filter_amount_knob->active = false;
    if (volume_attack_knob->active) {
        ((VstXSynth*)effect)->endEdit(VOLUME_ATTACK);
    }
    volume_attack_knob->active = false;
    if (volume_decay_knob->active) {
        ((VstXSynth*)effect)->endEdit(VOLUME_DECAY);
    }
    volume_decay_knob->active = false;
    if (volume_sustain_knob->active) {
        ((VstXSynth*)effect)->endEdit(VOLUME_SUSTAIN);
    }
    volume_sustain_knob->active = false;
    if (volume_release_knob->active) {
        ((VstXSynth*)effect)->endEdit(VOLUME_RELEASE);
    }
    volume_release_knob->active = false;
    if (master_volume_knob->active) {
        ((VstXSynth*)effect)->endEdit(MASTER_VOLUME);
    }
    master_volume_knob->active = false;
    if (osc2_freq_sensitivity_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC2_FREQ_SENSITIVITY);
    }
    osc2_freq_sensitivity_knob->active = false;
    if (osc3_freq_sensitivity_knob->active) {
        ((VstXSynth*)effect)->endEdit(OSC3_FREQ_SENSITIVITY);
    }
    osc3_freq_sensitivity_knob->active = false;
    if (release_on_knob->active) {
        ((VstXSynth*)effect)->endEdit(RELEASE_ON);
    }
    release_on_knob->active = false;
}

void editor_t::mouseMove(void) {
    if (pitch_bend_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            pitch_bend_knob->knobValue = 0.5;
        }
        else {
            pitch_bend_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(PITCH_BEND, pitch_bend_knob->knobValue);
    }
    if (mod_wheel_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mod_wheel_knob->knobValue = 0;
        }
        else {
            mod_wheel_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MOD_WHEEL, mod_wheel_knob->knobValue);
    }
    if (lfo_rate_normal_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            lfo_rate_normal_knob->knobValue = 0.25;
        }
        else {
            lfo_rate_normal_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(LFO_RATE_NORMAL, lfo_rate_normal_knob->knobValue);
    }
    if (lfo_rate_synced_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            lfo_rate_synced_knob->knobValue = (float)6/(20 - 1);
            lfo_rate_synced_knob->steppedValue = 6;
        }
        else {
            lfo_rate_synced_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(LFO_RATE_SYNCED, (float)lfo_rate_synced_knob->steppedValue/(20 - 1));
    }
    if (lfo_sync_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            lfo_sync_knob->knobValue = (float)0/(4 - 1);
            lfo_sync_knob->steppedValue = 0;
        }
        else {
            lfo_sync_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(LFO_SYNC, (float)lfo_sync_knob->steppedValue/(4 - 1));
    }
    if (fine_tune_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            fine_tune_knob->knobValue = 0.5;
        }
        else {
            fine_tune_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FINE_TUNE, fine_tune_knob->knobValue);
    }
    if (glide_rate_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            glide_rate_knob->knobValue = 0;
        }
        else {
            glide_rate_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(GLIDE_RATE, glide_rate_knob->knobValue);
    }
    if (mw_source_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mw_source_knob->knobValue = (float)0/(5 - 1);
            mw_source_knob->steppedValue = 0;
        }
        else {
            mw_source_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MW_SOURCE, (float)mw_source_knob->steppedValue/(5 - 1));
    }
    if (mw_destination_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mw_destination_knob->knobValue = (float)0/(6 - 1);
            mw_destination_knob->steppedValue = 0;
        }
        else {
            mw_destination_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MW_DESTINATION, (float)mw_destination_knob->steppedValue/(6 - 1));
    }
    if (mw_shaping_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mw_shaping_knob->knobValue = (float)3/(4 - 1);
            mw_shaping_knob->steppedValue = 3;
        }
        else {
            mw_shaping_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MW_SHAPING, (float)mw_shaping_knob->steppedValue/(4 - 1));
    }
    if (mw_amount_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mw_amount_knob->knobValue = 0;
        }
        else {
            mw_amount_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MW_AMOUNT, mw_amount_knob->knobValue);
    }
    if (on_source_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            on_source_knob->knobValue = (float)0/(5 - 1);
            on_source_knob->steppedValue = 0;
        }
        else {
            on_source_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(ON_SOURCE, (float)on_source_knob->steppedValue/(5 - 1));
    }
    if (on_destination_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            on_destination_knob->knobValue = (float)0/(6 - 1);
            on_destination_knob->steppedValue = 0;
        }
        else {
            on_destination_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(ON_DESTINATION, (float)on_destination_knob->steppedValue/(6 - 1));
    }
    if (on_shaping_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            on_shaping_knob->knobValue = (float)3/(4 - 1);
            on_shaping_knob->steppedValue = 3;
        }
        else {
            on_shaping_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(ON_SHAPING, (float)on_shaping_knob->steppedValue/(4 - 1));
    }
    if (on_amount_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            on_amount_knob->knobValue = 0;
        }
        else {
            on_amount_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(ON_AMOUNT, on_amount_knob->knobValue);
    }
    if (osc1_octave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc1_octave_knob->knobValue = (float)2/(6 - 1);
            osc1_octave_knob->steppedValue = 2;
        }
        else {
            osc1_octave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC1_OCTAVE, (float)osc1_octave_knob->steppedValue/(6 - 1));
    }
    if (osc1_wave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc1_wave_knob->knobValue = 0;
        }
        else {
            osc1_wave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC1_WAVE, osc1_wave_knob->knobValue);
    }
    if (one_two_sync_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            one_two_sync_knob->knobValue = (float)0/(2 - 1);
            one_two_sync_knob->steppedValue = 0;
        }
        else {
            one_two_sync_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(ONE_TWO_SYNC, (float)one_two_sync_knob->steppedValue/(2 - 1));
    }
    if (osc2_freq_normal_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_freq_normal_knob->knobValue = 0.5;
        }
        else {
            osc2_freq_normal_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_FREQ_NORMAL, osc2_freq_normal_knob->knobValue);
    }
    if (osc2_freq_sensitive_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_freq_sensitive_knob->knobValue = 0.5;
        }
        else {
            osc2_freq_sensitive_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_FREQ_SENSITIVE, osc2_freq_sensitive_knob->knobValue);
    }
    if (osc2_freq_semitones_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_freq_semitones_knob->knobValue = (float)7/(7 - -7);
            osc2_freq_semitones_knob->steppedValue = 7;
        }
        else {
            osc2_freq_semitones_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_FREQ_SEMITONES, (float)osc2_freq_semitones_knob->steppedValue/(7 - -7));
    }
    if (osc2_octave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_octave_knob->knobValue = (float)2/(6 - 1);
            osc2_octave_knob->steppedValue = 2;
        }
        else {
            osc2_octave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_OCTAVE, (float)osc2_octave_knob->steppedValue/(6 - 1));
    }
    if (osc2_wave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_wave_knob->knobValue = 0;
        }
        else {
            osc2_wave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_WAVE, osc2_wave_knob->knobValue);
    }
    if (osc3_freq_normal_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_freq_normal_knob->knobValue = 0.5;
        }
        else {
            osc3_freq_normal_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_FREQ_NORMAL, osc3_freq_normal_knob->knobValue);
    }
    if (osc3_freq_sensitive_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_freq_sensitive_knob->knobValue = 0.5;
        }
        else {
            osc3_freq_sensitive_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_FREQ_SENSITIVE, osc3_freq_sensitive_knob->knobValue);
    }
    if (osc3_freq_semitones_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_freq_semitones_knob->knobValue = (float)7/(7 - -7);
            osc3_freq_semitones_knob->steppedValue = 7;
        }
        else {
            osc3_freq_semitones_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_FREQ_SEMITONES, (float)osc3_freq_semitones_knob->steppedValue/(7 - -7));
    }
    if (osc3_octave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_octave_knob->knobValue = (float)2/(6 - 1);
            osc3_octave_knob->steppedValue = 2;
        }
        else {
            osc3_octave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_OCTAVE, (float)osc3_octave_knob->steppedValue/(6 - 1));
    }
    if (osc3_wave_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_wave_knob->knobValue = 0;
        }
        else {
            osc3_wave_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_WAVE, osc3_wave_knob->knobValue);
    }
    if (three_one_fm_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            three_one_fm_knob->knobValue = (float)0/(2 - 1);
            three_one_fm_knob->steppedValue = 0;
        }
        else {
            three_one_fm_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(THREE_ONE_FM, (float)three_one_fm_knob->steppedValue/(2 - 1));
    }
    if (three_kb_control_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            three_kb_control_knob->knobValue = (float)0/(2 - 1);
            three_kb_control_knob->steppedValue = 0;
        }
        else {
            three_kb_control_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(THREE_KB_CONTROL, (float)three_kb_control_knob->steppedValue/(2 - 1));
    }
    if (three_frequency_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            three_frequency_knob->knobValue = (float)0/(2 - 1);
            three_frequency_knob->steppedValue = 0;
        }
        else {
            three_frequency_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(THREE_FREQUENCY, (float)three_frequency_knob->steppedValue/(2 - 1));
    }
    if (osc1_mix_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc1_mix_knob->knobValue = 0.75;
        }
        else {
            osc1_mix_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC1_MIX, osc1_mix_knob->knobValue);
    }
    if (osc1_on_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc1_on_knob->knobValue = (float)1/(2 - 1);
            osc1_on_knob->steppedValue = 1;
        }
        else {
            osc1_on_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC1_ON, (float)osc1_on_knob->steppedValue/(2 - 1));
    }
    if (osc2_mix_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_mix_knob->knobValue = 0.75;
        }
        else {
            osc2_mix_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_MIX, osc2_mix_knob->knobValue);
    }
    if (osc2_on_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_on_knob->knobValue = (float)0/(2 - 1);
            osc2_on_knob->steppedValue = 0;
        }
        else {
            osc2_on_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_ON, (float)osc2_on_knob->steppedValue/(2 - 1));
    }
    if (osc3_mix_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_mix_knob->knobValue = 0.75;
        }
        else {
            osc3_mix_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_MIX, osc3_mix_knob->knobValue);
    }
    if (osc3_on_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_on_knob->knobValue = (float)0/(2 - 1);
            osc3_on_knob->steppedValue = 0;
        }
        else {
            osc3_on_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_ON, (float)osc3_on_knob->steppedValue/(2 - 1));
    }
    if (noise_mix_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            noise_mix_knob->knobValue = 0.75;
        }
        else {
            noise_mix_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(NOISE_MIX, noise_mix_knob->knobValue);
    }
    if (noise_on_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            noise_on_knob->knobValue = (float)0/(2 - 1);
            noise_on_knob->steppedValue = 0;
        }
        else {
            noise_on_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(NOISE_ON, (float)noise_on_knob->steppedValue/(2 - 1));
    }
    if (cutoff_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            cutoff_knob->knobValue = 0.75;
        }
        else {
            cutoff_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(CUTOFF, cutoff_knob->knobValue);
    }
    if (spacing_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            spacing_knob->knobValue = 0.5;
        }
        else {
            spacing_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(SPACING, spacing_knob->knobValue);
    }
    if (resonance_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            resonance_knob->knobValue = 0;
        }
        else {
            resonance_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(RESONANCE, resonance_knob->knobValue);
    }
    if (kb_cont_amount_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            kb_cont_amount_knob->knobValue = 1.0;
        }
        else {
            kb_cont_amount_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(KB_CONT_AMOUNT, kb_cont_amount_knob->knobValue);
    }
    if (mode_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            mode_knob->knobValue = (float)0/(2 - 1);
            mode_knob->steppedValue = 0;
        }
        else {
            mode_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MODE, (float)mode_knob->steppedValue/(2 - 1));
    }
    if (filter_attack_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            filter_attack_knob->knobValue = 0;
        }
        else {
            filter_attack_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_ATTACK, filter_attack_knob->knobValue);
    }
    if (filter_decay_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            filter_decay_knob->knobValue = 0;
        }
        else {
            filter_decay_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_DECAY, filter_decay_knob->knobValue);
    }
    if (filter_sustain_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            filter_sustain_knob->knobValue = 1.0;
        }
        else {
            filter_sustain_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_SUSTAIN, filter_sustain_knob->knobValue);
    }
    if (filter_release_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            filter_release_knob->knobValue = 0;
        }
        else {
            filter_release_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_RELEASE, filter_release_knob->knobValue);
    }
    if (filter_amount_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            filter_amount_knob->knobValue = 0.5;
        }
        else {
            filter_amount_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_AMOUNT, filter_amount_knob->knobValue);
    }
    if (volume_attack_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            volume_attack_knob->knobValue = 0;
        }
        else {
            volume_attack_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(VOLUME_ATTACK, volume_attack_knob->knobValue);
    }
    if (volume_decay_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            volume_decay_knob->knobValue = 0;
        }
        else {
            volume_decay_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(VOLUME_DECAY, volume_decay_knob->knobValue);
    }
    if (volume_sustain_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            volume_sustain_knob->knobValue = 1.0;
        }
        else {
            volume_sustain_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(VOLUME_SUSTAIN, volume_sustain_knob->knobValue);
    }
    if (volume_release_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            volume_release_knob->knobValue = 0;
        }
        else {
            volume_release_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(VOLUME_RELEASE, volume_release_knob->knobValue);
    }
    if (master_volume_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            master_volume_knob->knobValue = 0.75;
        }
        else {
            master_volume_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(MASTER_VOLUME, master_volume_knob->knobValue);
    }
    if (osc2_freq_sensitivity_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc2_freq_sensitivity_knob->knobValue = (float)0/(3 - 1);
            osc2_freq_sensitivity_knob->steppedValue = 0;
        }
        else {
            osc2_freq_sensitivity_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC2_FREQ_SENSITIVITY, (float)osc2_freq_sensitivity_knob->steppedValue/(3 - 1));
    }
    if (osc3_freq_sensitivity_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            osc3_freq_sensitivity_knob->knobValue = (float)0/(3 - 1);
            osc3_freq_sensitivity_knob->steppedValue = 0;
        }
        else {
            osc3_freq_sensitivity_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(OSC3_FREQ_SENSITIVITY, (float)osc3_freq_sensitivity_knob->steppedValue/(3 - 1));
    }
    if (release_on_knob->active) {
        if (GetKeyState(VK_CONTROL) < 0) {
            release_on_knob->knobValue = (float)1/(2 - 1);
            release_on_knob->steppedValue = 1;
        }
        else {
            release_on_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);
        }
        ((VstXSynth*)effect)->setParameterAutomated(RELEASE_ON, (float)release_on_knob->steppedValue/(2 - 1));
    }

    pitch_range_popup->hovering = false;
    pitch_range_popup->hover(myMouseHoverX, myMouseHoverY);
    pitch_bend_knob->hovering = false;
    pitch_bend_knob->hover(myMouseHoverX, myMouseHoverY);
    mod_wheel_knob->hovering = false;
    mod_wheel_knob->hover(myMouseHoverX, myMouseHoverY);
    lfo_rate_normal_knob->hovering = false;
    if (lfo_sync_knob->steppedValue == 0) {
        lfo_rate_normal_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    if (lfo_sync_knob->steppedValue == 1) {
        lfo_rate_normal_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    if (lfo_sync_knob->steppedValue == 2) {
        lfo_rate_normal_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    lfo_rate_synced_knob->hovering = false;
    if (lfo_sync_knob->steppedValue == 3) {
        lfo_rate_synced_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    lfo_sync_knob->hovering = false;
    lfo_sync_knob->hover(myMouseHoverX, myMouseHoverY);
    fine_tune_knob->hovering = false;
    fine_tune_knob->hover(myMouseHoverX, myMouseHoverY);
    glide_rate_knob->hovering = false;
    glide_rate_knob->hover(myMouseHoverX, myMouseHoverY);
    mw_source_knob->hovering = false;
    mw_source_knob->hover(myMouseHoverX, myMouseHoverY);
    mw_destination_knob->hovering = false;
    mw_destination_knob->hover(myMouseHoverX, myMouseHoverY);
    mw_shaping_knob->hovering = false;
    mw_shaping_knob->hover(myMouseHoverX, myMouseHoverY);
    mw_amount_knob->hovering = false;
    mw_amount_knob->hover(myMouseHoverX, myMouseHoverY);
    on_source_knob->hovering = false;
    on_source_knob->hover(myMouseHoverX, myMouseHoverY);
    on_destination_knob->hovering = false;
    on_destination_knob->hover(myMouseHoverX, myMouseHoverY);
    on_shaping_knob->hovering = false;
    on_shaping_knob->hover(myMouseHoverX, myMouseHoverY);
    on_amount_knob->hovering = false;
    on_amount_knob->hover(myMouseHoverX, myMouseHoverY);
    osc1_octave_knob->hovering = false;
    osc1_octave_knob->hover(myMouseHoverX, myMouseHoverY);
    osc1_wave_knob->hovering = false;
    osc1_wave_knob->hover(myMouseHoverX, myMouseHoverY);
    one_two_sync_knob->hovering = false;
    one_two_sync_knob->hover(myMouseHoverX, myMouseHoverY);
    osc2_freq_normal_knob->hovering = false;
    if (osc2_freq_sensitivity_knob->steppedValue == 0) {
        osc2_freq_normal_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc2_freq_sensitive_knob->hovering = false;
    if (osc2_freq_sensitivity_knob->steppedValue == 1) {
        osc2_freq_sensitive_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc2_freq_semitones_knob->hovering = false;
    if (osc2_freq_sensitivity_knob->steppedValue == 2) {
        osc2_freq_semitones_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc2_octave_knob->hovering = false;
    osc2_octave_knob->hover(myMouseHoverX, myMouseHoverY);
    osc2_wave_knob->hovering = false;
    osc2_wave_knob->hover(myMouseHoverX, myMouseHoverY);
    osc3_freq_normal_knob->hovering = false;
    if (osc3_freq_sensitivity_knob->steppedValue == 0) {
        osc3_freq_normal_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc3_freq_sensitive_knob->hovering = false;
    if (osc3_freq_sensitivity_knob->steppedValue == 1) {
        osc3_freq_sensitive_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc3_freq_semitones_knob->hovering = false;
    if (osc3_freq_sensitivity_knob->steppedValue == 2) {
        osc3_freq_semitones_knob->hover(myMouseHoverX, myMouseHoverY);
    }
    osc3_octave_knob->hovering = false;
    osc3_octave_knob->hover(myMouseHoverX, myMouseHoverY);
    osc3_wave_knob->hovering = false;
    osc3_wave_knob->hover(myMouseHoverX, myMouseHoverY);
    three_one_fm_knob->hovering = false;
    three_one_fm_knob->hover(myMouseHoverX, myMouseHoverY);
    three_kb_control_knob->hovering = false;
    three_kb_control_knob->hover(myMouseHoverX, myMouseHoverY);
    three_frequency_knob->hovering = false;
    three_frequency_knob->hover(myMouseHoverX, myMouseHoverY);
    osc1_mix_knob->hovering = false;
    osc1_mix_knob->hover(myMouseHoverX, myMouseHoverY);
    osc1_on_knob->hovering = false;
    osc1_on_knob->hover(myMouseHoverX, myMouseHoverY);
    osc2_mix_knob->hovering = false;
    osc2_mix_knob->hover(myMouseHoverX, myMouseHoverY);
    osc2_on_knob->hovering = false;
    osc2_on_knob->hover(myMouseHoverX, myMouseHoverY);
    osc3_mix_knob->hovering = false;
    osc3_mix_knob->hover(myMouseHoverX, myMouseHoverY);
    osc3_on_knob->hovering = false;
    osc3_on_knob->hover(myMouseHoverX, myMouseHoverY);
    noise_mix_knob->hovering = false;
    noise_mix_knob->hover(myMouseHoverX, myMouseHoverY);
    noise_on_knob->hovering = false;
    noise_on_knob->hover(myMouseHoverX, myMouseHoverY);
    cutoff_knob->hovering = false;
    cutoff_knob->hover(myMouseHoverX, myMouseHoverY);
    spacing_knob->hovering = false;
    spacing_knob->hover(myMouseHoverX, myMouseHoverY);
    resonance_knob->hovering = false;
    resonance_knob->hover(myMouseHoverX, myMouseHoverY);
    kb_cont_amount_knob->hovering = false;
    kb_cont_amount_knob->hover(myMouseHoverX, myMouseHoverY);
    mode_knob->hovering = false;
    mode_knob->hover(myMouseHoverX, myMouseHoverY);
    filter_attack_knob->hovering = false;
    filter_attack_knob->hover(myMouseHoverX, myMouseHoverY);
    filter_decay_knob->hovering = false;
    filter_decay_knob->hover(myMouseHoverX, myMouseHoverY);
    filter_sustain_knob->hovering = false;
    filter_sustain_knob->hover(myMouseHoverX, myMouseHoverY);
    filter_release_knob->hovering = false;
    filter_release_knob->hover(myMouseHoverX, myMouseHoverY);
    filter_amount_knob->hovering = false;
    filter_amount_knob->hover(myMouseHoverX, myMouseHoverY);
    volume_attack_knob->hovering = false;
    volume_attack_knob->hover(myMouseHoverX, myMouseHoverY);
    volume_decay_knob->hovering = false;
    volume_decay_knob->hover(myMouseHoverX, myMouseHoverY);
    volume_sustain_knob->hovering = false;
    volume_sustain_knob->hover(myMouseHoverX, myMouseHoverY);
    volume_release_knob->hovering = false;
    volume_release_knob->hover(myMouseHoverX, myMouseHoverY);
    master_volume_knob->hovering = false;
    master_volume_knob->hover(myMouseHoverX, myMouseHoverY);
    mw_pgm_source_popup->hovering = false;
    mw_pgm_source_popup->hover(myMouseHoverX, myMouseHoverY);
    mw_pgm_dest_popup->hovering = false;
    mw_pgm_dest_popup->hover(myMouseHoverX, myMouseHoverY);
    mw_pgm_shaping_popup->hovering = false;
    mw_pgm_shaping_popup->hover(myMouseHoverX, myMouseHoverY);
    on_pgm_source_popup->hovering = false;
    on_pgm_source_popup->hover(myMouseHoverX, myMouseHoverY);
    on_pgm_dest_popup->hovering = false;
    on_pgm_dest_popup->hover(myMouseHoverX, myMouseHoverY);
    on_pgm_shaping_popup->hovering = false;
    on_pgm_shaping_popup->hover(myMouseHoverX, myMouseHoverY);
    lp_poles_popup->hovering = false;
    lp_poles_popup->hover(myMouseHoverX, myMouseHoverY);
    hp_poles_popup->hovering = false;
    hp_poles_popup->hover(myMouseHoverX, myMouseHoverY);
    filter_circuit_popup->hovering = false;
    filter_circuit_popup->hover(myMouseHoverX, myMouseHoverY);
    noise_circuit_popup->hovering = false;
    noise_circuit_popup->hover(myMouseHoverX, myMouseHoverY);
    gate_popup->hovering = false;
    gate_popup->hover(myMouseHoverX, myMouseHoverY);
    kb_mode_popup->hovering = false;
    kb_mode_popup->hover(myMouseHoverX, myMouseHoverY);
    osc2_freq_sensitivity_knob->hovering = false;
    osc2_freq_sensitivity_knob->hover(myMouseHoverX, myMouseHoverY);
    osc3_freq_sensitivity_knob->hovering = false;
    osc3_freq_sensitivity_knob->hover(myMouseHoverX, myMouseHoverY);
    release_on_knob->hovering = false;
    release_on_knob->hover(myMouseHoverX, myMouseHoverY);
}

void editor_t::menuClicked(int item) {
    if (pitch_range_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(PITCH_RANGE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(PITCH_RANGE);
        }
        pitch_range_popup->learning = false;
    }
    if (pitch_bend_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(PITCH_BEND);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(PITCH_BEND);
        }
    }
    if (mod_wheel_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MOD_WHEEL);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MOD_WHEEL);
        }
    }
    if (lfo_rate_normal_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(LFO_RATE_NORMAL);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(LFO_RATE_NORMAL);
        }
    }
    if (lfo_rate_synced_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(LFO_RATE_SYNCED);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(LFO_RATE_SYNCED);
        }
    }
    if (lfo_sync_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(LFO_SYNC);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(LFO_SYNC);
        }
    }
    if (fine_tune_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FINE_TUNE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FINE_TUNE);
        }
    }
    if (glide_rate_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(GLIDE_RATE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(GLIDE_RATE);
        }
    }
    if (mw_source_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_SOURCE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_SOURCE);
        }
    }
    if (mw_destination_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_DESTINATION);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_DESTINATION);
        }
    }
    if (mw_shaping_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_SHAPING);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_SHAPING);
        }
    }
    if (mw_amount_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_AMOUNT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_AMOUNT);
        }
    }
    if (on_source_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_SOURCE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_SOURCE);
        }
    }
    if (on_destination_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_DESTINATION);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_DESTINATION);
        }
    }
    if (on_shaping_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_SHAPING);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_SHAPING);
        }
    }
    if (on_amount_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_AMOUNT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_AMOUNT);
        }
    }
    if (osc1_octave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC1_OCTAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC1_OCTAVE);
        }
    }
    if (osc1_wave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC1_WAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC1_WAVE);
        }
    }
    if (one_two_sync_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ONE_TWO_SYNC);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ONE_TWO_SYNC);
        }
    }
    if (osc2_freq_normal_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_FREQ_NORMAL);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_FREQ_NORMAL);
        }
    }
    if (osc2_freq_sensitive_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_FREQ_SENSITIVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_FREQ_SENSITIVE);
        }
    }
    if (osc2_freq_semitones_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_FREQ_SEMITONES);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_FREQ_SEMITONES);
        }
    }
    if (osc2_octave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_OCTAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_OCTAVE);
        }
    }
    if (osc2_wave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_WAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_WAVE);
        }
    }
    if (osc3_freq_normal_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_FREQ_NORMAL);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_FREQ_NORMAL);
        }
    }
    if (osc3_freq_sensitive_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_FREQ_SENSITIVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_FREQ_SENSITIVE);
        }
    }
    if (osc3_freq_semitones_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_FREQ_SEMITONES);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_FREQ_SEMITONES);
        }
    }
    if (osc3_octave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_OCTAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_OCTAVE);
        }
    }
    if (osc3_wave_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_WAVE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_WAVE);
        }
    }
    if (three_one_fm_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(THREE_ONE_FM);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(THREE_ONE_FM);
        }
    }
    if (three_kb_control_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(THREE_KB_CONTROL);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(THREE_KB_CONTROL);
        }
    }
    if (three_frequency_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(THREE_FREQUENCY);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(THREE_FREQUENCY);
        }
    }
    if (osc1_mix_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC1_MIX);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC1_MIX);
        }
    }
    if (osc1_on_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC1_ON);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC1_ON);
        }
    }
    if (osc2_mix_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_MIX);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_MIX);
        }
    }
    if (osc2_on_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_ON);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_ON);
        }
    }
    if (osc3_mix_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_MIX);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_MIX);
        }
    }
    if (osc3_on_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_ON);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_ON);
        }
    }
    if (noise_mix_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(NOISE_MIX);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(NOISE_MIX);
        }
    }
    if (noise_on_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(NOISE_ON);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(NOISE_ON);
        }
    }
    if (cutoff_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(CUTOFF);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(CUTOFF);
        }
    }
    if (spacing_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(SPACING);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(SPACING);
        }
    }
    if (resonance_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(RESONANCE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(RESONANCE);
        }
    }
    if (kb_cont_amount_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(KB_CONT_AMOUNT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(KB_CONT_AMOUNT);
        }
    }
    if (mode_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MODE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MODE);
        }
    }
    if (filter_attack_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_ATTACK);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_ATTACK);
        }
    }
    if (filter_decay_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_DECAY);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_DECAY);
        }
    }
    if (filter_sustain_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_SUSTAIN);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_SUSTAIN);
        }
    }
    if (filter_release_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_RELEASE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_RELEASE);
        }
    }
    if (filter_amount_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_AMOUNT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_AMOUNT);
        }
    }
    if (volume_attack_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(VOLUME_ATTACK);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(VOLUME_ATTACK);
        }
    }
    if (volume_decay_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(VOLUME_DECAY);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(VOLUME_DECAY);
        }
    }
    if (volume_sustain_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(VOLUME_SUSTAIN);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(VOLUME_SUSTAIN);
        }
    }
    if (volume_release_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(VOLUME_RELEASE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(VOLUME_RELEASE);
        }
    }
    if (master_volume_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MASTER_VOLUME);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MASTER_VOLUME);
        }
    }
    if (mw_pgm_source_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_PGM_SOURCE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_PGM_SOURCE);
        }
        mw_pgm_source_popup->learning = false;
    }
    if (mw_pgm_dest_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_PGM_DEST);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_PGM_DEST);
        }
        mw_pgm_dest_popup->learning = false;
    }
    if (mw_pgm_shaping_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(MW_PGM_SHAPING);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(MW_PGM_SHAPING);
        }
        mw_pgm_shaping_popup->learning = false;
    }
    if (on_pgm_source_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_PGM_SOURCE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_PGM_SOURCE);
        }
        on_pgm_source_popup->learning = false;
    }
    if (on_pgm_dest_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_PGM_DEST);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_PGM_DEST);
        }
        on_pgm_dest_popup->learning = false;
    }
    if (on_pgm_shaping_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(ON_PGM_SHAPING);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(ON_PGM_SHAPING);
        }
        on_pgm_shaping_popup->learning = false;
    }
    if (lp_poles_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(LP_POLES);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(LP_POLES);
        }
        lp_poles_popup->learning = false;
    }
    if (hp_poles_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(HP_POLES);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(HP_POLES);
        }
        hp_poles_popup->learning = false;
    }
    if (filter_circuit_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(FILTER_CIRCUIT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(FILTER_CIRCUIT);
        }
        filter_circuit_popup->learning = false;
    }
    if (noise_circuit_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(NOISE_CIRCUIT);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(NOISE_CIRCUIT);
        }
        noise_circuit_popup->learning = false;
    }
    if (gate_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(GATE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(GATE);
        }
        gate_popup->learning = false;
    }
    if (kb_mode_popup->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(KB_MODE);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(KB_MODE);
        }
        kb_mode_popup->learning = false;
    }
    if (osc2_freq_sensitivity_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC2_FREQ_SENSITIVITY);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC2_FREQ_SENSITIVITY);
        }
    }
    if (osc3_freq_sensitivity_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(OSC3_FREQ_SENSITIVITY);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(OSC3_FREQ_SENSITIVITY);
        }
    }
    if (release_on_knob->learning) {
        if (item == 0) {
            ((VstXSynth*)effect)->MIDILearn(RELEASE_ON);
        }
        else {
            ((VstXSynth*)effect)->MIDIForget(RELEASE_ON);
        }
    }

    if (pitch_range_popup->active) {
        pitch_range_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(PITCH_RANGE, (float)pitch_range_popup->selectedItem/(24 - 1));
        ((VstXSynth*)effect)->endEdit(PITCH_RANGE);
        pitch_range_popup->active = false;
    }
    if (mw_pgm_source_popup->active) {
        mw_pgm_source_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(MW_PGM_SOURCE, (float)mw_pgm_source_popup->selectedItem/(15 - 1));
        ((VstXSynth*)effect)->endEdit(MW_PGM_SOURCE);
        mw_pgm_source_popup->active = false;
    }
    if (mw_pgm_dest_popup->active) {
        mw_pgm_dest_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(MW_PGM_DEST, (float)mw_pgm_dest_popup->selectedItem/(9 - 1));
        ((VstXSynth*)effect)->endEdit(MW_PGM_DEST);
        mw_pgm_dest_popup->active = false;
    }
    if (mw_pgm_shaping_popup->active) {
        mw_pgm_shaping_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(MW_PGM_SHAPING, (float)mw_pgm_shaping_popup->selectedItem/(36 - 1));
        ((VstXSynth*)effect)->endEdit(MW_PGM_SHAPING);
        mw_pgm_shaping_popup->active = false;
    }
    if (on_pgm_source_popup->active) {
        on_pgm_source_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(ON_PGM_SOURCE, (float)on_pgm_source_popup->selectedItem/(15 - 1));
        ((VstXSynth*)effect)->endEdit(ON_PGM_SOURCE);
        on_pgm_source_popup->active = false;
    }
    if (on_pgm_dest_popup->active) {
        on_pgm_dest_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(ON_PGM_DEST, (float)on_pgm_dest_popup->selectedItem/(9 - 1));
        ((VstXSynth*)effect)->endEdit(ON_PGM_DEST);
        on_pgm_dest_popup->active = false;
    }
    if (on_pgm_shaping_popup->active) {
        on_pgm_shaping_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(ON_PGM_SHAPING, (float)on_pgm_shaping_popup->selectedItem/(36 - 1));
        ((VstXSynth*)effect)->endEdit(ON_PGM_SHAPING);
        on_pgm_shaping_popup->active = false;
    }
    if (lp_poles_popup->active) {
        lp_poles_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(LP_POLES, (float)lp_poles_popup->selectedItem/(4 - 1));
        ((VstXSynth*)effect)->endEdit(LP_POLES);
        lp_poles_popup->active = false;
    }
    if (hp_poles_popup->active) {
        hp_poles_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(HP_POLES, (float)hp_poles_popup->selectedItem/(4 - 1));
        ((VstXSynth*)effect)->endEdit(HP_POLES);
        hp_poles_popup->active = false;
    }
    if (filter_circuit_popup->active) {
        filter_circuit_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(FILTER_CIRCUIT, (float)filter_circuit_popup->selectedItem/(6 - 1));
        ((VstXSynth*)effect)->endEdit(FILTER_CIRCUIT);
        filter_circuit_popup->active = false;
    }
    if (noise_circuit_popup->active) {
        noise_circuit_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(NOISE_CIRCUIT, (float)noise_circuit_popup->selectedItem/(3 - 1));
        ((VstXSynth*)effect)->endEdit(NOISE_CIRCUIT);
        noise_circuit_popup->active = false;
    }
    if (gate_popup->active) {
        gate_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(GATE, (float)gate_popup->selectedItem/(3 - 1));
        ((VstXSynth*)effect)->endEdit(GATE);
        gate_popup->active = false;
    }
    if (kb_mode_popup->active) {
        kb_mode_popup->selectedItem = item;
        ((VstXSynth*)effect)->setParameterAutomated(KB_MODE, (float)kb_mode_popup->selectedItem/(4 - 1));
        ((VstXSynth*)effect)->endEdit(KB_MODE);
        kb_mode_popup->active = false;
    }
}

bool editor_t::controlsAreDirty(void) {
    if (pitch_bend_knob->isDirty()) return true;
    if (mod_wheel_knob->isDirty()) return true;
    if (lfo_rate_normal_knob->isDirty()) return true;
    if (lfo_rate_synced_knob->isDirty()) return true;
    if (lfo_sync_knob->isDirty()) return true;
    if (fine_tune_knob->isDirty()) return true;
    if (glide_rate_knob->isDirty()) return true;
    if (mw_source_knob->isDirty()) return true;
    if (mw_destination_knob->isDirty()) return true;
    if (mw_shaping_knob->isDirty()) return true;
    if (mw_amount_knob->isDirty()) return true;
    if (on_source_knob->isDirty()) return true;
    if (on_destination_knob->isDirty()) return true;
    if (on_shaping_knob->isDirty()) return true;
    if (on_amount_knob->isDirty()) return true;
    if (osc1_octave_knob->isDirty()) return true;
    if (osc1_wave_knob->isDirty()) return true;
    if (one_two_sync_knob->isDirty()) return true;
    if (osc2_freq_normal_knob->isDirty()) return true;
    if (osc2_freq_sensitive_knob->isDirty()) return true;
    if (osc2_freq_semitones_knob->isDirty()) return true;
    if (osc2_octave_knob->isDirty()) return true;
    if (osc2_wave_knob->isDirty()) return true;
    if (osc3_freq_normal_knob->isDirty()) return true;
    if (osc3_freq_sensitive_knob->isDirty()) return true;
    if (osc3_freq_semitones_knob->isDirty()) return true;
    if (osc3_octave_knob->isDirty()) return true;
    if (osc3_wave_knob->isDirty()) return true;
    if (three_one_fm_knob->isDirty()) return true;
    if (three_kb_control_knob->isDirty()) return true;
    if (three_frequency_knob->isDirty()) return true;
    if (osc1_mix_knob->isDirty()) return true;
    if (osc1_on_knob->isDirty()) return true;
    if (osc2_mix_knob->isDirty()) return true;
    if (osc2_on_knob->isDirty()) return true;
    if (osc3_mix_knob->isDirty()) return true;
    if (osc3_on_knob->isDirty()) return true;
    if (noise_mix_knob->isDirty()) return true;
    if (noise_on_knob->isDirty()) return true;
    if (cutoff_knob->isDirty()) return true;
    if (spacing_knob->isDirty()) return true;
    if (resonance_knob->isDirty()) return true;
    if (kb_cont_amount_knob->isDirty()) return true;
    if (mode_knob->isDirty()) return true;
    if (filter_attack_knob->isDirty()) return true;
    if (filter_decay_knob->isDirty()) return true;
    if (filter_sustain_knob->isDirty()) return true;
    if (filter_release_knob->isDirty()) return true;
    if (filter_amount_knob->isDirty()) return true;
    if (volume_attack_knob->isDirty()) return true;
    if (volume_decay_knob->isDirty()) return true;
    if (volume_sustain_knob->isDirty()) return true;
    if (volume_release_knob->isDirty()) return true;
    if (master_volume_knob->isDirty()) return true;
    if (osc2_freq_sensitivity_knob->isDirty()) return true;
    if (osc3_freq_sensitivity_knob->isDirty()) return true;
    if (release_on_knob->isDirty()) return true;
    return false;
}

void editor_t::paintControls(HWND hWnd, HDC memDC, BLENDFUNCTION bf) {
    pitch_range_popup->overlayControl(hWnd, memDC);
    pitch_bend_knob->stepped = false;
    pitch_bend_knob->overlayControl(hWnd, memDC, bf);
    mod_wheel_knob->stepped = false;
    mod_wheel_knob->overlayControl(hWnd, memDC, bf);
    lfo_rate_normal_knob->stepped = false;
    if (lfo_sync_knob->steppedValue == 0) {
        lfo_rate_normal_knob->overlayControl(hWnd, memDC, bf);
    }
    if (lfo_sync_knob->steppedValue == 1) {
        lfo_rate_normal_knob->overlayControl(hWnd, memDC, bf);
    }
    if (lfo_sync_knob->steppedValue == 2) {
        lfo_rate_normal_knob->overlayControl(hWnd, memDC, bf);
    }
    lfo_rate_synced_knob->stepped = true;
    if (lfo_sync_knob->steppedValue == 3) {
        lfo_rate_synced_knob->overlayControl(hWnd, memDC, bf);
    }
    lfo_sync_knob->stepped = true;
    lfo_sync_knob->overlayControl(hWnd, memDC, bf);
    fine_tune_knob->stepped = false;
    fine_tune_knob->overlayControl(hWnd, memDC, bf);
    glide_rate_knob->stepped = false;
    glide_rate_knob->overlayControl(hWnd, memDC, bf);
    mw_source_knob->stepped = true;
    mw_source_knob->overlayControl(hWnd, memDC, bf);
    mw_destination_knob->stepped = true;
    mw_destination_knob->overlayControl(hWnd, memDC, bf);
    mw_shaping_knob->stepped = true;
    mw_shaping_knob->overlayControl(hWnd, memDC, bf);
    mw_amount_knob->stepped = false;
    mw_amount_knob->overlayControl(hWnd, memDC, bf);
    on_source_knob->stepped = true;
    on_source_knob->overlayControl(hWnd, memDC, bf);
    on_destination_knob->stepped = true;
    on_destination_knob->overlayControl(hWnd, memDC, bf);
    on_shaping_knob->stepped = true;
    on_shaping_knob->overlayControl(hWnd, memDC, bf);
    on_amount_knob->stepped = false;
    on_amount_knob->overlayControl(hWnd, memDC, bf);
    osc1_octave_knob->stepped = true;
    osc1_octave_knob->overlayControl(hWnd, memDC, bf);
    osc1_wave_knob->stepped = false;
    osc1_wave_knob->overlayControl(hWnd, memDC, bf);
    one_two_sync_knob->stepped = true;
    one_two_sync_knob->overlayControl(hWnd, memDC, bf);
    osc2_freq_normal_knob->stepped = false;
    if (osc2_freq_sensitivity_knob->steppedValue == 0) {
        osc2_freq_normal_knob->overlayControl(hWnd, memDC, bf);
    }
    osc2_freq_sensitive_knob->stepped = false;
    if (osc2_freq_sensitivity_knob->steppedValue == 1) {
        osc2_freq_sensitive_knob->overlayControl(hWnd, memDC, bf);
    }
    osc2_freq_semitones_knob->stepped = true;
    if (osc2_freq_sensitivity_knob->steppedValue == 2) {
        osc2_freq_semitones_knob->overlayControl(hWnd, memDC, bf);
    }
    osc2_octave_knob->stepped = true;
    osc2_octave_knob->overlayControl(hWnd, memDC, bf);
    osc2_wave_knob->stepped = false;
    osc2_wave_knob->overlayControl(hWnd, memDC, bf);
    osc3_freq_normal_knob->stepped = false;
    if (osc3_freq_sensitivity_knob->steppedValue == 0) {
        osc3_freq_normal_knob->overlayControl(hWnd, memDC, bf);
    }
    osc3_freq_sensitive_knob->stepped = false;
    if (osc3_freq_sensitivity_knob->steppedValue == 1) {
        osc3_freq_sensitive_knob->overlayControl(hWnd, memDC, bf);
    }
    osc3_freq_semitones_knob->stepped = true;
    if (osc3_freq_sensitivity_knob->steppedValue == 2) {
        osc3_freq_semitones_knob->overlayControl(hWnd, memDC, bf);
    }
    osc3_octave_knob->stepped = true;
    osc3_octave_knob->overlayControl(hWnd, memDC, bf);
    osc3_wave_knob->stepped = false;
    osc3_wave_knob->overlayControl(hWnd, memDC, bf);
    three_one_fm_knob->stepped = true;
    three_one_fm_knob->overlayControl(hWnd, memDC, bf);
    three_kb_control_knob->stepped = true;
    three_kb_control_knob->overlayControl(hWnd, memDC, bf);
    three_frequency_knob->stepped = true;
    three_frequency_knob->overlayControl(hWnd, memDC, bf);
    osc1_mix_knob->stepped = false;
    osc1_mix_knob->overlayControl(hWnd, memDC, bf);
    osc1_on_knob->stepped = true;
    osc1_on_knob->overlayControl(hWnd, memDC, bf);
    osc2_mix_knob->stepped = false;
    osc2_mix_knob->overlayControl(hWnd, memDC, bf);
    osc2_on_knob->stepped = true;
    osc2_on_knob->overlayControl(hWnd, memDC, bf);
    osc3_mix_knob->stepped = false;
    osc3_mix_knob->overlayControl(hWnd, memDC, bf);
    osc3_on_knob->stepped = true;
    osc3_on_knob->overlayControl(hWnd, memDC, bf);
    noise_mix_knob->stepped = false;
    noise_mix_knob->overlayControl(hWnd, memDC, bf);
    noise_on_knob->stepped = true;
    noise_on_knob->overlayControl(hWnd, memDC, bf);
    cutoff_knob->stepped = false;
    cutoff_knob->overlayControl(hWnd, memDC, bf);
    spacing_knob->stepped = false;
    spacing_knob->overlayControl(hWnd, memDC, bf);
    resonance_knob->stepped = false;
    resonance_knob->overlayControl(hWnd, memDC, bf);
    kb_cont_amount_knob->stepped = false;
    kb_cont_amount_knob->overlayControl(hWnd, memDC, bf);
    mode_knob->stepped = true;
    mode_knob->overlayControl(hWnd, memDC, bf);
    filter_attack_knob->stepped = false;
    filter_attack_knob->overlayControl(hWnd, memDC, bf);
    filter_decay_knob->stepped = false;
    filter_decay_knob->overlayControl(hWnd, memDC, bf);
    filter_sustain_knob->stepped = false;
    filter_sustain_knob->overlayControl(hWnd, memDC, bf);
    filter_release_knob->stepped = false;
    filter_release_knob->overlayControl(hWnd, memDC, bf);
    filter_amount_knob->stepped = false;
    filter_amount_knob->overlayControl(hWnd, memDC, bf);
    volume_attack_knob->stepped = false;
    volume_attack_knob->overlayControl(hWnd, memDC, bf);
    volume_decay_knob->stepped = false;
    volume_decay_knob->overlayControl(hWnd, memDC, bf);
    volume_sustain_knob->stepped = false;
    volume_sustain_knob->overlayControl(hWnd, memDC, bf);
    volume_release_knob->stepped = false;
    volume_release_knob->overlayControl(hWnd, memDC, bf);
    master_volume_knob->stepped = false;
    master_volume_knob->overlayControl(hWnd, memDC, bf);
    mw_pgm_source_popup->overlayControl(hWnd, memDC);
    mw_pgm_dest_popup->overlayControl(hWnd, memDC);
    mw_pgm_shaping_popup->overlayControl(hWnd, memDC);
    on_pgm_source_popup->overlayControl(hWnd, memDC);
    on_pgm_dest_popup->overlayControl(hWnd, memDC);
    on_pgm_shaping_popup->overlayControl(hWnd, memDC);
    lp_poles_popup->overlayControl(hWnd, memDC);
    hp_poles_popup->overlayControl(hWnd, memDC);
    filter_circuit_popup->overlayControl(hWnd, memDC);
    noise_circuit_popup->overlayControl(hWnd, memDC);
    gate_popup->overlayControl(hWnd, memDC);
    kb_mode_popup->overlayControl(hWnd, memDC);
    osc2_freq_sensitivity_knob->stepped = true;
    osc2_freq_sensitivity_knob->overlayControl(hWnd, memDC, bf);
    osc3_freq_sensitivity_knob->stepped = true;
    osc3_freq_sensitivity_knob->overlayControl(hWnd, memDC, bf);
    release_on_knob->stepped = true;
    release_on_knob->overlayControl(hWnd, memDC, bf);
}

void editor_t::createControls(void) {
    pitch_range_popup = new popup_t(myWindow, PITCH_RANGE_X, PITCH_RANGE_Y, PITCH_RANGE_W, PITCH_RANGE_H, 24);
    pitch_range_popup->setMenuItem(0, "1");
    pitch_range_popup->setMenuItem(1, "2");
    pitch_range_popup->setMenuItem(2, "3");
    pitch_range_popup->setMenuItem(3, "4");
    pitch_range_popup->setMenuItem(4, "5");
    pitch_range_popup->setMenuItem(5, "6");
    pitch_range_popup->setMenuItem(6, "7");
    pitch_range_popup->setMenuItem(7, "8");
    pitch_range_popup->setMenuItem(8, "9");
    pitch_range_popup->setMenuItem(9, "10");
    pitch_range_popup->setMenuItem(10, "11");
    pitch_range_popup->setMenuItem(11, "12");
    pitch_range_popup->setMenuItem(12, "13");
    pitch_range_popup->setMenuItem(13, "14");
    pitch_range_popup->setMenuItem(14, "15");
    pitch_range_popup->setMenuItem(15, "16");
    pitch_range_popup->setMenuItem(16, "17");
    pitch_range_popup->setMenuItem(17, "18");
    pitch_range_popup->setMenuItem(18, "19");
    pitch_range_popup->setMenuItem(19, "20");
    pitch_range_popup->setMenuItem(20, "21");
    pitch_range_popup->setMenuItem(21, "22");
    pitch_range_popup->setMenuItem(22, "23");
    pitch_range_popup->setMenuItem(23, "24");
    HRSRC pitch_bend_resource = ::FindResource((HINSTANCE)hInstance, PITCH_BEND_RESOURCE, "PNG");
    pitch_bend_knob = new knob_t(myWindow, pitch_bend_resource, PITCH_BEND_X, PITCH_BEND_Y, PITCH_BEND_W, PITCH_BEND_H, PITCH_BEND_N);
    HRSRC mod_wheel_resource = ::FindResource((HINSTANCE)hInstance, MOD_WHEEL_RESOURCE, "PNG");
    mod_wheel_knob = new knob_t(myWindow, mod_wheel_resource, MOD_WHEEL_X, MOD_WHEEL_Y, MOD_WHEEL_W, MOD_WHEEL_H, MOD_WHEEL_N);
    HRSRC lfo_rate_normal_resource = ::FindResource((HINSTANCE)hInstance, LFO_RATE_NORMAL_RESOURCE, "PNG");
    lfo_rate_normal_knob = new knob_t(myWindow, lfo_rate_normal_resource, LFO_RATE_NORMAL_X, LFO_RATE_NORMAL_Y, LFO_RATE_NORMAL_W, LFO_RATE_NORMAL_H, LFO_RATE_NORMAL_N);
    HRSRC lfo_rate_synced_resource = ::FindResource((HINSTANCE)hInstance, LFO_RATE_SYNCED_RESOURCE, "PNG");
    lfo_rate_synced_knob = new knob_t(myWindow, lfo_rate_synced_resource, LFO_RATE_SYNCED_X, LFO_RATE_SYNCED_Y, LFO_RATE_SYNCED_W, LFO_RATE_SYNCED_H, LFO_RATE_SYNCED_N);
    lfo_rate_synced_knob->numSteps = 20;
    HRSRC lfo_sync_resource = ::FindResource((HINSTANCE)hInstance, LFO_SYNC_RESOURCE, "PNG");
    lfo_sync_knob = new knob_t(myWindow, lfo_sync_resource, LFO_SYNC_X, LFO_SYNC_Y, LFO_SYNC_W, LFO_SYNC_H, LFO_SYNC_N);
    lfo_sync_knob->numSteps = 4;
    HRSRC fine_tune_resource = ::FindResource((HINSTANCE)hInstance, FINE_TUNE_RESOURCE, "PNG");
    fine_tune_knob = new knob_t(myWindow, fine_tune_resource, FINE_TUNE_X, FINE_TUNE_Y, FINE_TUNE_W, FINE_TUNE_H, FINE_TUNE_N);
    fine_tune_knob->zeroSnap = true;
    HRSRC glide_rate_resource = ::FindResource((HINSTANCE)hInstance, GLIDE_RATE_RESOURCE, "PNG");
    glide_rate_knob = new knob_t(myWindow, glide_rate_resource, GLIDE_RATE_X, GLIDE_RATE_Y, GLIDE_RATE_W, GLIDE_RATE_H, GLIDE_RATE_N);
    HRSRC mw_source_resource = ::FindResource((HINSTANCE)hInstance, MW_SOURCE_RESOURCE, "PNG");
    mw_source_knob = new knob_t(myWindow, mw_source_resource, MW_SOURCE_X, MW_SOURCE_Y, MW_SOURCE_W, MW_SOURCE_H, MW_SOURCE_N);
    mw_source_knob->numSteps = 5;
    HRSRC mw_destination_resource = ::FindResource((HINSTANCE)hInstance, MW_DESTINATION_RESOURCE, "PNG");
    mw_destination_knob = new knob_t(myWindow, mw_destination_resource, MW_DESTINATION_X, MW_DESTINATION_Y, MW_DESTINATION_W, MW_DESTINATION_H, MW_DESTINATION_N);
    mw_destination_knob->numSteps = 6;
    HRSRC mw_shaping_resource = ::FindResource((HINSTANCE)hInstance, MW_SHAPING_RESOURCE, "PNG");
    mw_shaping_knob = new knob_t(myWindow, mw_shaping_resource, MW_SHAPING_X, MW_SHAPING_Y, MW_SHAPING_W, MW_SHAPING_H, MW_SHAPING_N);
    mw_shaping_knob->numSteps = 4;
    HRSRC mw_amount_resource = ::FindResource((HINSTANCE)hInstance, MW_AMOUNT_RESOURCE, "PNG");
    mw_amount_knob = new knob_t(myWindow, mw_amount_resource, MW_AMOUNT_X, MW_AMOUNT_Y, MW_AMOUNT_W, MW_AMOUNT_H, MW_AMOUNT_N);
    HRSRC on_source_resource = ::FindResource((HINSTANCE)hInstance, ON_SOURCE_RESOURCE, "PNG");
    on_source_knob = new knob_t(myWindow, on_source_resource, ON_SOURCE_X, ON_SOURCE_Y, ON_SOURCE_W, ON_SOURCE_H, ON_SOURCE_N);
    on_source_knob->numSteps = 5;
    HRSRC on_destination_resource = ::FindResource((HINSTANCE)hInstance, ON_DESTINATION_RESOURCE, "PNG");
    on_destination_knob = new knob_t(myWindow, on_destination_resource, ON_DESTINATION_X, ON_DESTINATION_Y, ON_DESTINATION_W, ON_DESTINATION_H, ON_DESTINATION_N);
    on_destination_knob->numSteps = 6;
    HRSRC on_shaping_resource = ::FindResource((HINSTANCE)hInstance, ON_SHAPING_RESOURCE, "PNG");
    on_shaping_knob = new knob_t(myWindow, on_shaping_resource, ON_SHAPING_X, ON_SHAPING_Y, ON_SHAPING_W, ON_SHAPING_H, ON_SHAPING_N);
    on_shaping_knob->numSteps = 4;
    HRSRC on_amount_resource = ::FindResource((HINSTANCE)hInstance, ON_AMOUNT_RESOURCE, "PNG");
    on_amount_knob = new knob_t(myWindow, on_amount_resource, ON_AMOUNT_X, ON_AMOUNT_Y, ON_AMOUNT_W, ON_AMOUNT_H, ON_AMOUNT_N);
    HRSRC osc1_octave_resource = ::FindResource((HINSTANCE)hInstance, OSC1_OCTAVE_RESOURCE, "PNG");
    osc1_octave_knob = new knob_t(myWindow, osc1_octave_resource, OSC1_OCTAVE_X, OSC1_OCTAVE_Y, OSC1_OCTAVE_W, OSC1_OCTAVE_H, OSC1_OCTAVE_N);
    osc1_octave_knob->numSteps = 6;
    HRSRC osc1_wave_resource = ::FindResource((HINSTANCE)hInstance, OSC1_WAVE_RESOURCE, "PNG");
    osc1_wave_knob = new knob_t(myWindow, osc1_wave_resource, OSC1_WAVE_X, OSC1_WAVE_Y, OSC1_WAVE_W, OSC1_WAVE_H, OSC1_WAVE_N);
    HRSRC one_two_sync_resource = ::FindResource((HINSTANCE)hInstance, ONE_TWO_SYNC_RESOURCE, "PNG");
    one_two_sync_knob = new knob_t(myWindow, one_two_sync_resource, ONE_TWO_SYNC_X, ONE_TWO_SYNC_Y, ONE_TWO_SYNC_W, ONE_TWO_SYNC_H, ONE_TWO_SYNC_N);
    one_two_sync_knob->numSteps = 2;
    HRSRC osc2_freq_normal_resource = ::FindResource((HINSTANCE)hInstance, OSC2_FREQ_NORMAL_RESOURCE, "PNG");
    osc2_freq_normal_knob = new knob_t(myWindow, osc2_freq_normal_resource, OSC2_FREQ_NORMAL_X, OSC2_FREQ_NORMAL_Y, OSC2_FREQ_NORMAL_W, OSC2_FREQ_NORMAL_H, OSC2_FREQ_NORMAL_N);
    osc2_freq_normal_knob->zeroSnap = true;
    HRSRC osc2_freq_sensitive_resource = ::FindResource((HINSTANCE)hInstance, OSC2_FREQ_SENSITIVE_RESOURCE, "PNG");
    osc2_freq_sensitive_knob = new knob_t(myWindow, osc2_freq_sensitive_resource, OSC2_FREQ_SENSITIVE_X, OSC2_FREQ_SENSITIVE_Y, OSC2_FREQ_SENSITIVE_W, OSC2_FREQ_SENSITIVE_H, OSC2_FREQ_SENSITIVE_N);
    osc2_freq_sensitive_knob->zeroSnap = true;
    HRSRC osc2_freq_semitones_resource = ::FindResource((HINSTANCE)hInstance, OSC2_FREQ_SEMITONES_RESOURCE, "PNG");
    osc2_freq_semitones_knob = new knob_t(myWindow, osc2_freq_semitones_resource, OSC2_FREQ_SEMITONES_X, OSC2_FREQ_SEMITONES_Y, OSC2_FREQ_SEMITONES_W, OSC2_FREQ_SEMITONES_H, OSC2_FREQ_SEMITONES_N);
    osc2_freq_semitones_knob->numSteps = 14 + 1;
    osc2_freq_semitones_knob->zeroSnap = true;
    HRSRC osc2_octave_resource = ::FindResource((HINSTANCE)hInstance, OSC2_OCTAVE_RESOURCE, "PNG");
    osc2_octave_knob = new knob_t(myWindow, osc2_octave_resource, OSC2_OCTAVE_X, OSC2_OCTAVE_Y, OSC2_OCTAVE_W, OSC2_OCTAVE_H, OSC2_OCTAVE_N);
    osc2_octave_knob->numSteps = 6;
    HRSRC osc2_wave_resource = ::FindResource((HINSTANCE)hInstance, OSC2_WAVE_RESOURCE, "PNG");
    osc2_wave_knob = new knob_t(myWindow, osc2_wave_resource, OSC2_WAVE_X, OSC2_WAVE_Y, OSC2_WAVE_W, OSC2_WAVE_H, OSC2_WAVE_N);
    HRSRC osc3_freq_normal_resource = ::FindResource((HINSTANCE)hInstance, OSC3_FREQ_NORMAL_RESOURCE, "PNG");
    osc3_freq_normal_knob = new knob_t(myWindow, osc3_freq_normal_resource, OSC3_FREQ_NORMAL_X, OSC3_FREQ_NORMAL_Y, OSC3_FREQ_NORMAL_W, OSC3_FREQ_NORMAL_H, OSC3_FREQ_NORMAL_N);
    osc3_freq_normal_knob->zeroSnap = true;
    HRSRC osc3_freq_sensitive_resource = ::FindResource((HINSTANCE)hInstance, OSC3_FREQ_SENSITIVE_RESOURCE, "PNG");
    osc3_freq_sensitive_knob = new knob_t(myWindow, osc3_freq_sensitive_resource, OSC3_FREQ_SENSITIVE_X, OSC3_FREQ_SENSITIVE_Y, OSC3_FREQ_SENSITIVE_W, OSC3_FREQ_SENSITIVE_H, OSC3_FREQ_SENSITIVE_N);
    osc3_freq_sensitive_knob->zeroSnap = true;
    HRSRC osc3_freq_semitones_resource = ::FindResource((HINSTANCE)hInstance, OSC3_FREQ_SEMITONES_RESOURCE, "PNG");
    osc3_freq_semitones_knob = new knob_t(myWindow, osc3_freq_semitones_resource, OSC3_FREQ_SEMITONES_X, OSC3_FREQ_SEMITONES_Y, OSC3_FREQ_SEMITONES_W, OSC3_FREQ_SEMITONES_H, OSC3_FREQ_SEMITONES_N);
    osc3_freq_semitones_knob->numSteps = 14 + 1;
    osc3_freq_semitones_knob->zeroSnap = true;
    HRSRC osc3_octave_resource = ::FindResource((HINSTANCE)hInstance, OSC3_OCTAVE_RESOURCE, "PNG");
    osc3_octave_knob = new knob_t(myWindow, osc3_octave_resource, OSC3_OCTAVE_X, OSC3_OCTAVE_Y, OSC3_OCTAVE_W, OSC3_OCTAVE_H, OSC3_OCTAVE_N);
    osc3_octave_knob->numSteps = 6;
    HRSRC osc3_wave_resource = ::FindResource((HINSTANCE)hInstance, OSC3_WAVE_RESOURCE, "PNG");
    osc3_wave_knob = new knob_t(myWindow, osc3_wave_resource, OSC3_WAVE_X, OSC3_WAVE_Y, OSC3_WAVE_W, OSC3_WAVE_H, OSC3_WAVE_N);
    HRSRC three_one_fm_resource = ::FindResource((HINSTANCE)hInstance, THREE_ONE_FM_RESOURCE, "PNG");
    three_one_fm_knob = new knob_t(myWindow, three_one_fm_resource, THREE_ONE_FM_X, THREE_ONE_FM_Y, THREE_ONE_FM_W, THREE_ONE_FM_H, THREE_ONE_FM_N);
    three_one_fm_knob->numSteps = 2;
    HRSRC three_kb_control_resource = ::FindResource((HINSTANCE)hInstance, THREE_KB_CONTROL_RESOURCE, "PNG");
    three_kb_control_knob = new knob_t(myWindow, three_kb_control_resource, THREE_KB_CONTROL_X, THREE_KB_CONTROL_Y, THREE_KB_CONTROL_W, THREE_KB_CONTROL_H, THREE_KB_CONTROL_N);
    three_kb_control_knob->numSteps = 2;
    HRSRC three_frequency_resource = ::FindResource((HINSTANCE)hInstance, THREE_FREQUENCY_RESOURCE, "PNG");
    three_frequency_knob = new knob_t(myWindow, three_frequency_resource, THREE_FREQUENCY_X, THREE_FREQUENCY_Y, THREE_FREQUENCY_W, THREE_FREQUENCY_H, THREE_FREQUENCY_N);
    three_frequency_knob->numSteps = 2;
    HRSRC osc1_mix_resource = ::FindResource((HINSTANCE)hInstance, OSC1_MIX_RESOURCE, "PNG");
    osc1_mix_knob = new knob_t(myWindow, osc1_mix_resource, OSC1_MIX_X, OSC1_MIX_Y, OSC1_MIX_W, OSC1_MIX_H, OSC1_MIX_N);
    HRSRC osc1_on_resource = ::FindResource((HINSTANCE)hInstance, OSC1_ON_RESOURCE, "PNG");
    osc1_on_knob = new knob_t(myWindow, osc1_on_resource, OSC1_ON_X, OSC1_ON_Y, OSC1_ON_W, OSC1_ON_H, OSC1_ON_N);
    osc1_on_knob->numSteps = 2;
    HRSRC osc2_mix_resource = ::FindResource((HINSTANCE)hInstance, OSC2_MIX_RESOURCE, "PNG");
    osc2_mix_knob = new knob_t(myWindow, osc2_mix_resource, OSC2_MIX_X, OSC2_MIX_Y, OSC2_MIX_W, OSC2_MIX_H, OSC2_MIX_N);
    HRSRC osc2_on_resource = ::FindResource((HINSTANCE)hInstance, OSC2_ON_RESOURCE, "PNG");
    osc2_on_knob = new knob_t(myWindow, osc2_on_resource, OSC2_ON_X, OSC2_ON_Y, OSC2_ON_W, OSC2_ON_H, OSC2_ON_N);
    osc2_on_knob->numSteps = 2;
    HRSRC osc3_mix_resource = ::FindResource((HINSTANCE)hInstance, OSC3_MIX_RESOURCE, "PNG");
    osc3_mix_knob = new knob_t(myWindow, osc3_mix_resource, OSC3_MIX_X, OSC3_MIX_Y, OSC3_MIX_W, OSC3_MIX_H, OSC3_MIX_N);
    HRSRC osc3_on_resource = ::FindResource((HINSTANCE)hInstance, OSC3_ON_RESOURCE, "PNG");
    osc3_on_knob = new knob_t(myWindow, osc3_on_resource, OSC3_ON_X, OSC3_ON_Y, OSC3_ON_W, OSC3_ON_H, OSC3_ON_N);
    osc3_on_knob->numSteps = 2;
    HRSRC noise_mix_resource = ::FindResource((HINSTANCE)hInstance, NOISE_MIX_RESOURCE, "PNG");
    noise_mix_knob = new knob_t(myWindow, noise_mix_resource, NOISE_MIX_X, NOISE_MIX_Y, NOISE_MIX_W, NOISE_MIX_H, NOISE_MIX_N);
    HRSRC noise_on_resource = ::FindResource((HINSTANCE)hInstance, NOISE_ON_RESOURCE, "PNG");
    noise_on_knob = new knob_t(myWindow, noise_on_resource, NOISE_ON_X, NOISE_ON_Y, NOISE_ON_W, NOISE_ON_H, NOISE_ON_N);
    noise_on_knob->numSteps = 2;
    HRSRC cutoff_resource = ::FindResource((HINSTANCE)hInstance, CUTOFF_RESOURCE, "PNG");
    cutoff_knob = new knob_t(myWindow, cutoff_resource, CUTOFF_X, CUTOFF_Y, CUTOFF_W, CUTOFF_H, CUTOFF_N);
    HRSRC spacing_resource = ::FindResource((HINSTANCE)hInstance, SPACING_RESOURCE, "PNG");
    spacing_knob = new knob_t(myWindow, spacing_resource, SPACING_X, SPACING_Y, SPACING_W, SPACING_H, SPACING_N);
    HRSRC resonance_resource = ::FindResource((HINSTANCE)hInstance, RESONANCE_RESOURCE, "PNG");
    resonance_knob = new knob_t(myWindow, resonance_resource, RESONANCE_X, RESONANCE_Y, RESONANCE_W, RESONANCE_H, RESONANCE_N);
    HRSRC kb_cont_amount_resource = ::FindResource((HINSTANCE)hInstance, KB_CONT_AMOUNT_RESOURCE, "PNG");
    kb_cont_amount_knob = new knob_t(myWindow, kb_cont_amount_resource, KB_CONT_AMOUNT_X, KB_CONT_AMOUNT_Y, KB_CONT_AMOUNT_W, KB_CONT_AMOUNT_H, KB_CONT_AMOUNT_N);
    HRSRC mode_resource = ::FindResource((HINSTANCE)hInstance, MODE_RESOURCE, "PNG");
    mode_knob = new knob_t(myWindow, mode_resource, MODE_X, MODE_Y, MODE_W, MODE_H, MODE_N);
    mode_knob->numSteps = 2;
    HRSRC filter_attack_resource = ::FindResource((HINSTANCE)hInstance, FILTER_ATTACK_RESOURCE, "PNG");
    filter_attack_knob = new knob_t(myWindow, filter_attack_resource, FILTER_ATTACK_X, FILTER_ATTACK_Y, FILTER_ATTACK_W, FILTER_ATTACK_H, FILTER_ATTACK_N);
    HRSRC filter_decay_resource = ::FindResource((HINSTANCE)hInstance, FILTER_DECAY_RESOURCE, "PNG");
    filter_decay_knob = new knob_t(myWindow, filter_decay_resource, FILTER_DECAY_X, FILTER_DECAY_Y, FILTER_DECAY_W, FILTER_DECAY_H, FILTER_DECAY_N);
    HRSRC filter_sustain_resource = ::FindResource((HINSTANCE)hInstance, FILTER_SUSTAIN_RESOURCE, "PNG");
    filter_sustain_knob = new knob_t(myWindow, filter_sustain_resource, FILTER_SUSTAIN_X, FILTER_SUSTAIN_Y, FILTER_SUSTAIN_W, FILTER_SUSTAIN_H, FILTER_SUSTAIN_N);
    HRSRC filter_release_resource = ::FindResource((HINSTANCE)hInstance, FILTER_RELEASE_RESOURCE, "PNG");
    filter_release_knob = new knob_t(myWindow, filter_release_resource, FILTER_RELEASE_X, FILTER_RELEASE_Y, FILTER_RELEASE_W, FILTER_RELEASE_H, FILTER_RELEASE_N);
    HRSRC filter_amount_resource = ::FindResource((HINSTANCE)hInstance, FILTER_AMOUNT_RESOURCE, "PNG");
    filter_amount_knob = new knob_t(myWindow, filter_amount_resource, FILTER_AMOUNT_X, FILTER_AMOUNT_Y, FILTER_AMOUNT_W, FILTER_AMOUNT_H, FILTER_AMOUNT_N);
    HRSRC volume_attack_resource = ::FindResource((HINSTANCE)hInstance, VOLUME_ATTACK_RESOURCE, "PNG");
    volume_attack_knob = new knob_t(myWindow, volume_attack_resource, VOLUME_ATTACK_X, VOLUME_ATTACK_Y, VOLUME_ATTACK_W, VOLUME_ATTACK_H, VOLUME_ATTACK_N);
    HRSRC volume_decay_resource = ::FindResource((HINSTANCE)hInstance, VOLUME_DECAY_RESOURCE, "PNG");
    volume_decay_knob = new knob_t(myWindow, volume_decay_resource, VOLUME_DECAY_X, VOLUME_DECAY_Y, VOLUME_DECAY_W, VOLUME_DECAY_H, VOLUME_DECAY_N);
    HRSRC volume_sustain_resource = ::FindResource((HINSTANCE)hInstance, VOLUME_SUSTAIN_RESOURCE, "PNG");
    volume_sustain_knob = new knob_t(myWindow, volume_sustain_resource, VOLUME_SUSTAIN_X, VOLUME_SUSTAIN_Y, VOLUME_SUSTAIN_W, VOLUME_SUSTAIN_H, VOLUME_SUSTAIN_N);
    HRSRC volume_release_resource = ::FindResource((HINSTANCE)hInstance, VOLUME_RELEASE_RESOURCE, "PNG");
    volume_release_knob = new knob_t(myWindow, volume_release_resource, VOLUME_RELEASE_X, VOLUME_RELEASE_Y, VOLUME_RELEASE_W, VOLUME_RELEASE_H, VOLUME_RELEASE_N);
    HRSRC master_volume_resource = ::FindResource((HINSTANCE)hInstance, MASTER_VOLUME_RESOURCE, "PNG");
    master_volume_knob = new knob_t(myWindow, master_volume_resource, MASTER_VOLUME_X, MASTER_VOLUME_Y, MASTER_VOLUME_W, MASTER_VOLUME_H, MASTER_VOLUME_N);
    mw_pgm_source_popup = new popup_t(myWindow, MW_PGM_SOURCE_X, MW_PGM_SOURCE_Y, MW_PGM_SOURCE_W, MW_PGM_SOURCE_H, 15);
    mw_pgm_source_popup->setMenuItem(0, "Off");
    mw_pgm_source_popup->setMenuItem(1, "Constant");
    mw_pgm_source_popup->setMenuItem(2, "-Constant");
    mw_pgm_source_popup->setMenuItem(3, "Noise");
    mw_pgm_source_popup->setMenuItem(4, "Filt Env");
    mw_pgm_source_popup->setMenuItem(5, "-Filt Env");
    mw_pgm_source_popup->setMenuItem(6, "S - F. Env");
    mw_pgm_source_popup->setMenuItem(7, "F. Env - S");
    mw_pgm_source_popup->setMenuItem(8, "Vol Env");
    mw_pgm_source_popup->setMenuItem(9, "-Vol Env");
    mw_pgm_source_popup->setMenuItem(10, "S - V. Env");
    mw_pgm_source_popup->setMenuItem(11, "V. Env - S");
    mw_pgm_source_popup->setMenuItem(12, "S+H Filt");
    mw_pgm_source_popup->setMenuItem(13, "Osc 1");
    mw_pgm_source_popup->setMenuItem(14, "Osc 2");
    mw_pgm_dest_popup = new popup_t(myWindow, MW_PGM_DEST_X, MW_PGM_DEST_Y, MW_PGM_DEST_W, MW_PGM_DEST_H, 9);
    mw_pgm_dest_popup->setMenuItem(0, "LFO Rate");
    mw_pgm_dest_popup->setMenuItem(1, "Resonance");
    mw_pgm_dest_popup->setMenuItem(2, "Spacing");
    mw_pgm_dest_popup->setMenuItem(3, "Pan");
    mw_pgm_dest_popup->setMenuItem(4, "Osc 1 Amt");
    mw_pgm_dest_popup->setMenuItem(5, "Osc 2 Amt");
    mw_pgm_dest_popup->setMenuItem(6, "Osc 3 Amt");
    mw_pgm_dest_popup->setMenuItem(7, "Noise Amt");
    mw_pgm_dest_popup->setMenuItem(8, "Master Vol");
    mw_pgm_shaping_popup = new popup_t(myWindow, MW_PGM_SHAPING_X, MW_PGM_SHAPING_Y, MW_PGM_SHAPING_W, MW_PGM_SHAPING_H, 36);
    mw_pgm_shaping_popup->setMenuItem(0, "Off");
    mw_pgm_shaping_popup->setMenuItem(1, "Constant");
    mw_pgm_shaping_popup->setMenuItem(2, "PW");
    mw_pgm_shaping_popup->setMenuItem(3, "MW");
    mw_pgm_shaping_popup->setMenuItem(4, "Note");
    mw_pgm_shaping_popup->setMenuItem(5, "LFO Rate");
    mw_pgm_shaping_popup->setMenuItem(6, "Glide");
    mw_pgm_shaping_popup->setMenuItem(7, "MW Amt");
    mw_pgm_shaping_popup->setMenuItem(8, "On Amt");
    mw_pgm_shaping_popup->setMenuItem(9, "On Bus");
    mw_pgm_shaping_popup->setMenuItem(10, "1 Octave");
    mw_pgm_shaping_popup->setMenuItem(11, "1 Wave");
    mw_pgm_shaping_popup->setMenuItem(12, "2 Freq");
    mw_pgm_shaping_popup->setMenuItem(13, "2 Octave");
    mw_pgm_shaping_popup->setMenuItem(14, "2 Wave");
    mw_pgm_shaping_popup->setMenuItem(15, "3 Freq");
    mw_pgm_shaping_popup->setMenuItem(16, "3 Octave");
    mw_pgm_shaping_popup->setMenuItem(17, "3 Wave");
    mw_pgm_shaping_popup->setMenuItem(18, "Osc 1 Amt");
    mw_pgm_shaping_popup->setMenuItem(19, "Osc 2 Amt");
    mw_pgm_shaping_popup->setMenuItem(20, "Osc 3 Amt");
    mw_pgm_shaping_popup->setMenuItem(21, "Noise Amt");
    mw_pgm_shaping_popup->setMenuItem(22, "Cutoff");
    mw_pgm_shaping_popup->setMenuItem(23, "Spacing");
    mw_pgm_shaping_popup->setMenuItem(24, "Resonance");
    mw_pgm_shaping_popup->setMenuItem(25, "KB Amt");
    mw_pgm_shaping_popup->setMenuItem(26, "Filt Att");
    mw_pgm_shaping_popup->setMenuItem(27, "Filt Dec");
    mw_pgm_shaping_popup->setMenuItem(28, "Filt Sus");
    mw_pgm_shaping_popup->setMenuItem(29, "Filt Rel");
    mw_pgm_shaping_popup->setMenuItem(30, "Filt Amt");
    mw_pgm_shaping_popup->setMenuItem(31, "Vol Att");
    mw_pgm_shaping_popup->setMenuItem(32, "Vol Dec");
    mw_pgm_shaping_popup->setMenuItem(33, "Vol Sus");
    mw_pgm_shaping_popup->setMenuItem(34, "Vol Rel");
    mw_pgm_shaping_popup->setMenuItem(35, "Master Vol");
    on_pgm_source_popup = new popup_t(myWindow, ON_PGM_SOURCE_X, ON_PGM_SOURCE_Y, ON_PGM_SOURCE_W, ON_PGM_SOURCE_H, 15);
    on_pgm_source_popup->setMenuItem(0, "Off");
    on_pgm_source_popup->setMenuItem(1, "Constant");
    on_pgm_source_popup->setMenuItem(2, "-Constant");
    on_pgm_source_popup->setMenuItem(3, "Noise");
    on_pgm_source_popup->setMenuItem(4, "Filt Env");
    on_pgm_source_popup->setMenuItem(5, "-Filt Env");
    on_pgm_source_popup->setMenuItem(6, "S - F. Env");
    on_pgm_source_popup->setMenuItem(7, "F. Env - S");
    on_pgm_source_popup->setMenuItem(8, "Vol Env");
    on_pgm_source_popup->setMenuItem(9, "-Vol Env");
    on_pgm_source_popup->setMenuItem(10, "S - V. Env");
    on_pgm_source_popup->setMenuItem(11, "V. Env - S");
    on_pgm_source_popup->setMenuItem(12, "S+H Filt");
    on_pgm_source_popup->setMenuItem(13, "Osc 1");
    on_pgm_source_popup->setMenuItem(14, "Osc 2");
    on_pgm_dest_popup = new popup_t(myWindow, ON_PGM_DEST_X, ON_PGM_DEST_Y, ON_PGM_DEST_W, ON_PGM_DEST_H, 9);
    on_pgm_dest_popup->setMenuItem(0, "LFO Rate");
    on_pgm_dest_popup->setMenuItem(1, "Resonance");
    on_pgm_dest_popup->setMenuItem(2, "Spacing");
    on_pgm_dest_popup->setMenuItem(3, "Pan");
    on_pgm_dest_popup->setMenuItem(4, "Osc 1 Amt");
    on_pgm_dest_popup->setMenuItem(5, "Osc 2 Amt");
    on_pgm_dest_popup->setMenuItem(6, "Osc 3 Amt");
    on_pgm_dest_popup->setMenuItem(7, "Noise Amt");
    on_pgm_dest_popup->setMenuItem(8, "Master Vol");
    on_pgm_shaping_popup = new popup_t(myWindow, ON_PGM_SHAPING_X, ON_PGM_SHAPING_Y, ON_PGM_SHAPING_W, ON_PGM_SHAPING_H, 36);
    on_pgm_shaping_popup->setMenuItem(0, "Off");
    on_pgm_shaping_popup->setMenuItem(1, "Constant");
    on_pgm_shaping_popup->setMenuItem(2, "PW");
    on_pgm_shaping_popup->setMenuItem(3, "MW");
    on_pgm_shaping_popup->setMenuItem(4, "Note");
    on_pgm_shaping_popup->setMenuItem(5, "LFO Rate");
    on_pgm_shaping_popup->setMenuItem(6, "Glide");
    on_pgm_shaping_popup->setMenuItem(7, "MW Amt");
    on_pgm_shaping_popup->setMenuItem(8, "MW Bus");
    on_pgm_shaping_popup->setMenuItem(9, "On Amt");
    on_pgm_shaping_popup->setMenuItem(10, "1 Octave");
    on_pgm_shaping_popup->setMenuItem(11, "1 Wave");
    on_pgm_shaping_popup->setMenuItem(12, "2 Freq");
    on_pgm_shaping_popup->setMenuItem(13, "2 Octave");
    on_pgm_shaping_popup->setMenuItem(14, "2 Wave");
    on_pgm_shaping_popup->setMenuItem(15, "3 Freq");
    on_pgm_shaping_popup->setMenuItem(16, "3 Octave");
    on_pgm_shaping_popup->setMenuItem(17, "3 Wave");
    on_pgm_shaping_popup->setMenuItem(18, "Osc 1 Amt");
    on_pgm_shaping_popup->setMenuItem(19, "Osc 2 Amt");
    on_pgm_shaping_popup->setMenuItem(20, "Osc 3 Amt");
    on_pgm_shaping_popup->setMenuItem(21, "Noise Amt");
    on_pgm_shaping_popup->setMenuItem(22, "Cutoff");
    on_pgm_shaping_popup->setMenuItem(23, "Spacing");
    on_pgm_shaping_popup->setMenuItem(24, "Resonance");
    on_pgm_shaping_popup->setMenuItem(25, "KB Amt");
    on_pgm_shaping_popup->setMenuItem(26, "Filt Att");
    on_pgm_shaping_popup->setMenuItem(27, "Filt Dec");
    on_pgm_shaping_popup->setMenuItem(28, "Filt Sus");
    on_pgm_shaping_popup->setMenuItem(29, "Filt Rel");
    on_pgm_shaping_popup->setMenuItem(30, "Filt Amt");
    on_pgm_shaping_popup->setMenuItem(31, "Vol Att");
    on_pgm_shaping_popup->setMenuItem(32, "Vol Dec");
    on_pgm_shaping_popup->setMenuItem(33, "Vol Sus");
    on_pgm_shaping_popup->setMenuItem(34, "Vol Rel");
    on_pgm_shaping_popup->setMenuItem(35, "Master Vol");
    lp_poles_popup = new popup_t(myWindow, LP_POLES_X, LP_POLES_Y, LP_POLES_W, LP_POLES_H, 4);
    lp_poles_popup->setMenuItem(0, "1");
    lp_poles_popup->setMenuItem(1, "2");
    lp_poles_popup->setMenuItem(2, "3");
    lp_poles_popup->setMenuItem(3, "4");
    hp_poles_popup = new popup_t(myWindow, HP_POLES_X, HP_POLES_Y, HP_POLES_W, HP_POLES_H, 4);
    hp_poles_popup->setMenuItem(0, "1");
    hp_poles_popup->setMenuItem(1, "2");
    hp_poles_popup->setMenuItem(2, "3");
    hp_poles_popup->setMenuItem(3, "4");
    filter_circuit_popup = new popup_t(myWindow, FILTER_CIRCUIT_X, FILTER_CIRCUIT_Y, FILTER_CIRCUIT_W, FILTER_CIRCUIT_H, 6);
    filter_circuit_popup->setMenuItem(0, "Standard");
    filter_circuit_popup->setMenuItem(1, "HQ");
    filter_circuit_popup->setMenuItem(2, "Bypass");
    filter_circuit_popup->setMenuItem(3, "Drive I");
    filter_circuit_popup->setMenuItem(4, "Drive II");
    filter_circuit_popup->setMenuItem(5, "Drive III");
    noise_circuit_popup = new popup_t(myWindow, NOISE_CIRCUIT_X, NOISE_CIRCUIT_Y, NOISE_CIRCUIT_W, NOISE_CIRCUIT_H, 3);
    noise_circuit_popup->setMenuItem(0, "Classic");
    noise_circuit_popup->setMenuItem(1, "White");
    noise_circuit_popup->setMenuItem(2, "Pink");
    gate_popup = new popup_t(myWindow, GATE_X, GATE_Y, GATE_W, GATE_H, 3);
    gate_popup->setMenuItem(0, "Legato");
    gate_popup->setMenuItem(1, "On");
    gate_popup->setMenuItem(2, "Retrigger");
    kb_mode_popup = new popup_t(myWindow, KB_MODE_X, KB_MODE_Y, KB_MODE_W, KB_MODE_H, 4);
    kb_mode_popup->setMenuItem(0, "Last");
    kb_mode_popup->setMenuItem(1, "Lowest");
    kb_mode_popup->setMenuItem(2, "Highest");
    kb_mode_popup->setMenuItem(3, "Single");
    HRSRC osc2_freq_sensitivity_resource = ::FindResource((HINSTANCE)hInstance, OSC2_FREQ_SENSITIVITY_RESOURCE, "PNG");
    osc2_freq_sensitivity_knob = new knob_t(myWindow, osc2_freq_sensitivity_resource, OSC2_FREQ_SENSITIVITY_X, OSC2_FREQ_SENSITIVITY_Y, OSC2_FREQ_SENSITIVITY_W, OSC2_FREQ_SENSITIVITY_H, OSC2_FREQ_SENSITIVITY_N);
    osc2_freq_sensitivity_knob->numSteps = 3;
    HRSRC osc3_freq_sensitivity_resource = ::FindResource((HINSTANCE)hInstance, OSC3_FREQ_SENSITIVITY_RESOURCE, "PNG");
    osc3_freq_sensitivity_knob = new knob_t(myWindow, osc3_freq_sensitivity_resource, OSC3_FREQ_SENSITIVITY_X, OSC3_FREQ_SENSITIVITY_Y, OSC3_FREQ_SENSITIVITY_W, OSC3_FREQ_SENSITIVITY_H, OSC3_FREQ_SENSITIVITY_N);
    osc3_freq_sensitivity_knob->numSteps = 3;
    HRSRC release_on_resource = ::FindResource((HINSTANCE)hInstance, RELEASE_ON_RESOURCE, "PNG");
    release_on_knob = new knob_t(myWindow, release_on_resource, RELEASE_ON_X, RELEASE_ON_Y, RELEASE_ON_W, RELEASE_ON_H, RELEASE_ON_N);
    release_on_knob->numSteps = 2;
    // defaults
    pitch_range_popup->selectedItem = 11;
    pitch_bend_knob->knobValue = 0.5;
    mod_wheel_knob->knobValue = 0;
    lfo_rate_normal_knob->knobValue = 0.25;
    lfo_rate_synced_knob->knobValue = (float)6/(20 - 1);
    lfo_rate_synced_knob->steppedValue = 6;
    lfo_sync_knob->knobValue = (float)0/(4 - 1);
    lfo_sync_knob->steppedValue = 0;
    fine_tune_knob->knobValue = 0.5;
    glide_rate_knob->knobValue = 0;
    mw_source_knob->knobValue = (float)0/(5 - 1);
    mw_source_knob->steppedValue = 0;
    mw_destination_knob->knobValue = (float)0/(6 - 1);
    mw_destination_knob->steppedValue = 0;
    mw_shaping_knob->knobValue = (float)3/(4 - 1);
    mw_shaping_knob->steppedValue = 3;
    mw_amount_knob->knobValue = 0;
    on_source_knob->knobValue = (float)0/(5 - 1);
    on_source_knob->steppedValue = 0;
    on_destination_knob->knobValue = (float)0/(6 - 1);
    on_destination_knob->steppedValue = 0;
    on_shaping_knob->knobValue = (float)3/(4 - 1);
    on_shaping_knob->steppedValue = 3;
    on_amount_knob->knobValue = 0;
    osc1_octave_knob->knobValue = (float)2/(6 - 1);
    osc1_octave_knob->steppedValue = 2;
    osc1_wave_knob->knobValue = 0;
    one_two_sync_knob->knobValue = (float)0/(2 - 1);
    one_two_sync_knob->steppedValue = 0;
    osc2_freq_normal_knob->knobValue = 0.5;
    osc2_freq_sensitive_knob->knobValue = 0.5;
    osc2_freq_semitones_knob->knobValue = (float)7/(7 - -7);
    osc2_freq_semitones_knob->steppedValue = 7;
    osc2_octave_knob->knobValue = (float)2/(6 - 1);
    osc2_octave_knob->steppedValue = 2;
    osc2_wave_knob->knobValue = 0;
    osc3_freq_normal_knob->knobValue = 0.5;
    osc3_freq_sensitive_knob->knobValue = 0.5;
    osc3_freq_semitones_knob->knobValue = (float)7/(7 - -7);
    osc3_freq_semitones_knob->steppedValue = 7;
    osc3_octave_knob->knobValue = (float)2/(6 - 1);
    osc3_octave_knob->steppedValue = 2;
    osc3_wave_knob->knobValue = 0;
    three_one_fm_knob->knobValue = (float)0/(2 - 1);
    three_one_fm_knob->steppedValue = 0;
    three_kb_control_knob->knobValue = (float)0/(2 - 1);
    three_kb_control_knob->steppedValue = 0;
    three_frequency_knob->knobValue = (float)0/(2 - 1);
    three_frequency_knob->steppedValue = 0;
    osc1_mix_knob->knobValue = 0.75;
    osc1_on_knob->knobValue = (float)1/(2 - 1);
    osc1_on_knob->steppedValue = 1;
    osc2_mix_knob->knobValue = 0.75;
    osc2_on_knob->knobValue = (float)0/(2 - 1);
    osc2_on_knob->steppedValue = 0;
    osc3_mix_knob->knobValue = 0.75;
    osc3_on_knob->knobValue = (float)0/(2 - 1);
    osc3_on_knob->steppedValue = 0;
    noise_mix_knob->knobValue = 0.75;
    noise_on_knob->knobValue = (float)0/(2 - 1);
    noise_on_knob->steppedValue = 0;
    cutoff_knob->knobValue = 0.75;
    spacing_knob->knobValue = 0.5;
    resonance_knob->knobValue = 0;
    kb_cont_amount_knob->knobValue = 1.0;
    mode_knob->knobValue = (float)0/(2 - 1);
    mode_knob->steppedValue = 0;
    filter_attack_knob->knobValue = 0;
    filter_decay_knob->knobValue = 0;
    filter_sustain_knob->knobValue = 1.0;
    filter_release_knob->knobValue = 0;
    filter_amount_knob->knobValue = 0.5;
    volume_attack_knob->knobValue = 0;
    volume_decay_knob->knobValue = 0;
    volume_sustain_knob->knobValue = 1.0;
    volume_release_knob->knobValue = 0;
    master_volume_knob->knobValue = 0.75;
    mw_pgm_source_popup->selectedItem = 3;
    mw_pgm_dest_popup->selectedItem = 0;
    mw_pgm_shaping_popup->selectedItem = 1;
    on_pgm_source_popup->selectedItem = 3;
    on_pgm_dest_popup->selectedItem = 0;
    on_pgm_shaping_popup->selectedItem = 1;
    lp_poles_popup->selectedItem = 3;
    hp_poles_popup->selectedItem = 0;
    filter_circuit_popup->selectedItem = 0;
    noise_circuit_popup->selectedItem = 0;
    gate_popup->selectedItem = 0;
    kb_mode_popup->selectedItem = 0;
    osc2_freq_sensitivity_knob->knobValue = (float)0/(3 - 1);
    osc2_freq_sensitivity_knob->steppedValue = 0;
    osc3_freq_sensitivity_knob->knobValue = (float)0/(3 - 1);
    osc3_freq_sensitivity_knob->steppedValue = 0;
    release_on_knob->knobValue = (float)1/(2 - 1);
    release_on_knob->steppedValue = 1;
}

void editor_t::setParameterToEditorFromDSP(int index, float value) {
    if (index == PITCH_RANGE) {
        pitch_range_popup->selectedItem = (int)(value*(24 - 1) + 0.5);
    }
    if (index == PITCH_BEND) {
        pitch_bend_knob->knobValue = value;
    }
    if (index == MOD_WHEEL) {
        mod_wheel_knob->knobValue = value;
    }
    if (index == LFO_RATE_NORMAL) {
        lfo_rate_normal_knob->knobValue = value;
    }
    if (index == LFO_RATE_SYNCED) {
        lfo_rate_synced_knob->knobValue = value;
        lfo_rate_synced_knob->steppedValue = (int)(value*(20 - 1) + 0.5);
    }
    if (index == LFO_SYNC) {
        lfo_sync_knob->knobValue = value;
        lfo_sync_knob->steppedValue = (int)(value*(4 - 1) + 0.5);
    }
    if (index == FINE_TUNE) {
        fine_tune_knob->knobValue = value;
    }
    if (index == GLIDE_RATE) {
        glide_rate_knob->knobValue = value;
    }
    if (index == MW_SOURCE) {
        mw_source_knob->knobValue = value;
        mw_source_knob->steppedValue = (int)(value*(5 - 1) + 0.5);
    }
    if (index == MW_DESTINATION) {
        mw_destination_knob->knobValue = value;
        mw_destination_knob->steppedValue = (int)(value*(6 - 1) + 0.5);
    }
    if (index == MW_SHAPING) {
        mw_shaping_knob->knobValue = value;
        mw_shaping_knob->steppedValue = (int)(value*(4 - 1) + 0.5);
    }
    if (index == MW_AMOUNT) {
        mw_amount_knob->knobValue = value;
    }
    if (index == ON_SOURCE) {
        on_source_knob->knobValue = value;
        on_source_knob->steppedValue = (int)(value*(5 - 1) + 0.5);
    }
    if (index == ON_DESTINATION) {
        on_destination_knob->knobValue = value;
        on_destination_knob->steppedValue = (int)(value*(6 - 1) + 0.5);
    }
    if (index == ON_SHAPING) {
        on_shaping_knob->knobValue = value;
        on_shaping_knob->steppedValue = (int)(value*(4 - 1) + 0.5);
    }
    if (index == ON_AMOUNT) {
        on_amount_knob->knobValue = value;
    }
    if (index == OSC1_OCTAVE) {
        osc1_octave_knob->knobValue = value;
        osc1_octave_knob->steppedValue = (int)(value*(6 - 1) + 0.5);
    }
    if (index == OSC1_WAVE) {
        osc1_wave_knob->knobValue = value;
    }
    if (index == ONE_TWO_SYNC) {
        one_two_sync_knob->knobValue = value;
        one_two_sync_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == OSC2_FREQ_NORMAL) {
        osc2_freq_normal_knob->knobValue = value;
    }
    if (index == OSC2_FREQ_SENSITIVE) {
        osc2_freq_sensitive_knob->knobValue = value;
    }
    if (index == OSC2_FREQ_SEMITONES) {
        osc2_freq_semitones_knob->knobValue = value;
        osc2_freq_semitones_knob->steppedValue = (int)(value*(7 - -7) + 0.5);
    }
    if (index == OSC2_OCTAVE) {
        osc2_octave_knob->knobValue = value;
        osc2_octave_knob->steppedValue = (int)(value*(6 - 1) + 0.5);
    }
    if (index == OSC2_WAVE) {
        osc2_wave_knob->knobValue = value;
    }
    if (index == OSC3_FREQ_NORMAL) {
        osc3_freq_normal_knob->knobValue = value;
    }
    if (index == OSC3_FREQ_SENSITIVE) {
        osc3_freq_sensitive_knob->knobValue = value;
    }
    if (index == OSC3_FREQ_SEMITONES) {
        osc3_freq_semitones_knob->knobValue = value;
        osc3_freq_semitones_knob->steppedValue = (int)(value*(7 - -7) + 0.5);
    }
    if (index == OSC3_OCTAVE) {
        osc3_octave_knob->knobValue = value;
        osc3_octave_knob->steppedValue = (int)(value*(6 - 1) + 0.5);
    }
    if (index == OSC3_WAVE) {
        osc3_wave_knob->knobValue = value;
    }
    if (index == THREE_ONE_FM) {
        three_one_fm_knob->knobValue = value;
        three_one_fm_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == THREE_KB_CONTROL) {
        three_kb_control_knob->knobValue = value;
        three_kb_control_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == THREE_FREQUENCY) {
        three_frequency_knob->knobValue = value;
        three_frequency_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == OSC1_MIX) {
        osc1_mix_knob->knobValue = value;
    }
    if (index == OSC1_ON) {
        osc1_on_knob->knobValue = value;
        osc1_on_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == OSC2_MIX) {
        osc2_mix_knob->knobValue = value;
    }
    if (index == OSC2_ON) {
        osc2_on_knob->knobValue = value;
        osc2_on_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == OSC3_MIX) {
        osc3_mix_knob->knobValue = value;
    }
    if (index == OSC3_ON) {
        osc3_on_knob->knobValue = value;
        osc3_on_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == NOISE_MIX) {
        noise_mix_knob->knobValue = value;
    }
    if (index == NOISE_ON) {
        noise_on_knob->knobValue = value;
        noise_on_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == CUTOFF) {
        cutoff_knob->knobValue = value;
    }
    if (index == SPACING) {
        spacing_knob->knobValue = value;
    }
    if (index == RESONANCE) {
        resonance_knob->knobValue = value;
    }
    if (index == RESONANCE_COMPENSATION) {
    }
    if (index == KB_CONT_AMOUNT) {
        kb_cont_amount_knob->knobValue = value;
    }
    if (index == MODE) {
        mode_knob->knobValue = value;
        mode_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == FILTER_ATTACK) {
        filter_attack_knob->knobValue = value;
    }
    if (index == FILTER_DECAY) {
        filter_decay_knob->knobValue = value;
    }
    if (index == FILTER_SUSTAIN) {
        filter_sustain_knob->knobValue = value;
    }
    if (index == FILTER_RELEASE) {
        filter_release_knob->knobValue = value;
    }
    if (index == FILTER_AMOUNT) {
        filter_amount_knob->knobValue = value;
    }
    if (index == VOLUME_ATTACK) {
        volume_attack_knob->knobValue = value;
    }
    if (index == VOLUME_DECAY) {
        volume_decay_knob->knobValue = value;
    }
    if (index == VOLUME_SUSTAIN) {
        volume_sustain_knob->knobValue = value;
    }
    if (index == VOLUME_RELEASE) {
        volume_release_knob->knobValue = value;
    }
    if (index == MASTER_VOLUME) {
        master_volume_knob->knobValue = value;
    }
    if (index == MW_PGM_SOURCE) {
        mw_pgm_source_popup->selectedItem = (int)(value*(15 - 1) + 0.5);
    }
    if (index == MW_PGM_DEST) {
        mw_pgm_dest_popup->selectedItem = (int)(value*(9 - 1) + 0.5);
    }
    if (index == MW_PGM_SHAPING) {
        mw_pgm_shaping_popup->selectedItem = (int)(value*(36 - 1) + 0.5);
    }
    if (index == ON_PGM_SOURCE) {
        on_pgm_source_popup->selectedItem = (int)(value*(15 - 1) + 0.5);
    }
    if (index == ON_PGM_DEST) {
        on_pgm_dest_popup->selectedItem = (int)(value*(9 - 1) + 0.5);
    }
    if (index == ON_PGM_SHAPING) {
        on_pgm_shaping_popup->selectedItem = (int)(value*(36 - 1) + 0.5);
    }
    if (index == LP_POLES) {
        lp_poles_popup->selectedItem = (int)(value*(4 - 1) + 0.5);
    }
    if (index == HP_POLES) {
        hp_poles_popup->selectedItem = (int)(value*(4 - 1) + 0.5);
    }
    if (index == FILTER_CIRCUIT) {
        filter_circuit_popup->selectedItem = (int)(value*(6 - 1) + 0.5);
    }
    if (index == NOISE_CIRCUIT) {
        noise_circuit_popup->selectedItem = (int)(value*(3 - 1) + 0.5);
    }
    if (index == GATE) {
        gate_popup->selectedItem = (int)(value*(3 - 1) + 0.5);
    }
    if (index == KB_MODE) {
        kb_mode_popup->selectedItem = (int)(value*(4 - 1) + 0.5);
    }
    if (index == OSC2_FREQ_SENSITIVITY) {
        osc2_freq_sensitivity_knob->knobValue = value;
        osc2_freq_sensitivity_knob->steppedValue = (int)(value*(3 - 1) + 0.5);
    }
    if (index == OSC3_FREQ_SENSITIVITY) {
        osc3_freq_sensitivity_knob->knobValue = value;
        osc3_freq_sensitivity_knob->steppedValue = (int)(value*(3 - 1) + 0.5);
    }
    if (index == GLIDE_ON) {
    }
    if (index == RELEASE_ON) {
        release_on_knob->knobValue = value;
        release_on_knob->steppedValue = (int)(value*(2 - 1) + 0.5);
    }
    if (index == OSC1_STRETCH) {
    }
    if (index == OSC2_STRETCH) {
    }
    if (index == OSC3_STRETCH) {
    }
    if (index == DRIFT_AMOUNT) {
    }
    if (IsWindowVisible(myWindow)) {
        InvalidateRect(myWindow, NULL, true);
    }
}

void editor_t::deleteControls(void) {
    delete pitch_range_popup;
    delete pitch_bend_knob;
    delete mod_wheel_knob;
    delete lfo_rate_normal_knob;
    delete lfo_rate_synced_knob;
    delete lfo_sync_knob;
    delete fine_tune_knob;
    delete glide_rate_knob;
    delete mw_source_knob;
    delete mw_destination_knob;
    delete mw_shaping_knob;
    delete mw_amount_knob;
    delete on_source_knob;
    delete on_destination_knob;
    delete on_shaping_knob;
    delete on_amount_knob;
    delete osc1_octave_knob;
    delete osc1_wave_knob;
    delete one_two_sync_knob;
    delete osc2_freq_normal_knob;
    delete osc2_freq_sensitive_knob;
    delete osc2_freq_semitones_knob;
    delete osc2_octave_knob;
    delete osc2_wave_knob;
    delete osc3_freq_normal_knob;
    delete osc3_freq_sensitive_knob;
    delete osc3_freq_semitones_knob;
    delete osc3_octave_knob;
    delete osc3_wave_knob;
    delete three_one_fm_knob;
    delete three_kb_control_knob;
    delete three_frequency_knob;
    delete osc1_mix_knob;
    delete osc1_on_knob;
    delete osc2_mix_knob;
    delete osc2_on_knob;
    delete osc3_mix_knob;
    delete osc3_on_knob;
    delete noise_mix_knob;
    delete noise_on_knob;
    delete cutoff_knob;
    delete spacing_knob;
    delete resonance_knob;
    delete kb_cont_amount_knob;
    delete mode_knob;
    delete filter_attack_knob;
    delete filter_decay_knob;
    delete filter_sustain_knob;
    delete filter_release_knob;
    delete filter_amount_knob;
    delete volume_attack_knob;
    delete volume_decay_knob;
    delete volume_sustain_knob;
    delete volume_release_knob;
    delete master_volume_knob;
    delete mw_pgm_source_popup;
    delete mw_pgm_dest_popup;
    delete mw_pgm_shaping_popup;
    delete on_pgm_source_popup;
    delete on_pgm_dest_popup;
    delete on_pgm_shaping_popup;
    delete lp_poles_popup;
    delete hp_poles_popup;
    delete filter_circuit_popup;
    delete noise_circuit_popup;
    delete gate_popup;
    delete kb_mode_popup;
    delete osc2_freq_sensitivity_knob;
    delete osc3_freq_sensitivity_knob;
    delete release_on_knob;
}
// %END_GENERATE%

editor_t::editor_t(AudioEffect* effect) : AEffEditor (effect) {
    myWindow = NULL;
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
	HRSRC hResource = NULL;
	hResource = ::FindResource((HINSTANCE)hInstance, PANEL_RESOURCE, "PNG");
	panel = LoadBitmap(hResource, getWidth(), getHeight());
	hResource = ::FindResource((HINSTANCE)hInstance, UP_ARROW_RESOURCE, "PNG");
	upArrowButton = LoadBitmap(hResource, UP_ARROW_W_SCALED, UP_ARROW_H_SCALED);
	hResource = ::FindResource((HINSTANCE)hInstance, DOWN_ARROW_RESOURCE, "PNG");
	downArrowButton = LoadBitmap(hResource, DOWN_ARROW_W_SCALED, DOWN_ARROW_H_SCALED);
	hResource = ::FindResource((HINSTANCE)hInstance, OPEN_PATCH_RESOURCE, "PNG");
	openPatchButton = LoadBitmap(hResource, OPEN_PATCH_W_SCALED, OPEN_PATCH_H_SCALED);
	hResource = ::FindResource((HINSTANCE)hInstance, SAVE_PATCH_RESOURCE, "PNG");
	savePatchButton = LoadBitmap(hResource, SAVE_PATCH_W_SCALED, SAVE_PATCH_H_SCALED);
	hResource = ::FindResource((HINSTANCE)hInstance, GATE_LED_RESOURCE, "PNG");
	gateLED = LoadBitmap(hResource, GATE_LED_W_SCALED, GATE_LED_H_SCALED);

	createControls();
	mod_wheel_knob->sensitivity = 0.009f;
	pitch_bend_knob->sensitivity = 0.009f;

	myRect = new ERect;
	myRect->top = 0;
	myRect->left = 0;
	myRect->bottom = getHeight();
	myRect->right = getWidth();

	patchName = new char[4*kVstMaxProgNameLen];
	sprintf(patchName, "Default");

	toolTipActive = false;
	patchListActive = false;
	directoryActive = false;

	myMouseDownX = 0;
	myMouseDownY = 0;
	myMouseHoverX = 0;
	myMouseHoverY = 0;
	myMouseMoveX = 0;
	myMouseMoveY = 0;

	gateLEDValue = 0;
}

editor_t::~editor_t ()
{
    KillTimer(myWindow, IDT_TIMER_TOOLTIP);
    DestroyWindow(myWindow);
	DeleteObject(panel);
	DeleteObject(openPatchButton);
	DeleteObject(savePatchButton);
	DeleteObject(gateLED);
	Gdiplus::GdiplusShutdown(gdiplusToken);
	deleteControls();
    delete myRect;
    delete patchName;
}

AudioEffect* editor_t::getEffect(void) {
    return effect;
}

bool editor_t::getRect(ERect** rect) {
    *rect = myRect;
    return true;
}

bool editor_t::open(void* ptr) {
    // Base class needs copy of ptr
    AEffEditor::open(ptr);

    // Create a handle to the VST parent window

    HWND parent = HWND(ptr);
    
    // debug message
    //char message[64];
    //sprintf(message, "open ptr: %x\n", (unsigned int)ptr);
    //OutputDebugString(message);

    const char className[] = "VK-1 Viking Synthesizer";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WinProc;
    wc.hInstance = (HINSTANCE)hInstance;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&wc);

    // Create a child window within the VST parent window
    myWindow = CreateWindowEx(0, className, className, WS_CHILD, CW_USEDEFAULT, CW_USEDEFAULT, getWidth(), getHeight(), parent, NULL, (HINSTANCE)hInstance, NULL);
    SetWindowLongPtr(myWindow, GWLP_USERDATA, (LONG_PTR)this);
    SetWindowPos(myWindow, 0, 0, 0, getWidth(), getHeight(), SWP_SHOWWINDOW);

    createToolTip();

    return true;
}

void editor_t::close(void) {
    KillTimer(myWindow, IDT_TIMER_TOOLTIP);
    DestroyWindow(myWindow);
}

void editor_t::setParameter(int index, float value) {
	((VstXSynth*)effect)->setParameterAutomated(index, value);
	setParameterToEditorFromDSP(index, value);
}

void editor_t::setPatchNameToEditorFromDSP(const char *newPatchName) {
	strncpy(patchName, newPatchName, 4*kVstMaxProgNameLen);
}

void editor_t::setPresetToEditorFromDSP(int preset) {
	((VstXSynth*)effect)->getProgramLongNameIndexed(0, preset, patchName);
	if (IsWindowVisible(myWindow)) {
		InvalidateRect(myWindow, NULL, true);
	}
}

const char *editor_t::getPatchNameToDSPFromEditor(void) {
	return patchName;
}

void editor_t::setGateLEDToEditorFromDSP(int value) {
	gateLEDValue = value;
	if (IsWindowVisible(myWindow)) {
		InvalidateRect(myWindow, NULL, true);
	}
}
