#include <windows.h>
#include <gdiplus.h>
#include "knob.h"
#include "bitmap.h"

knob_t::knob_t(HWND hWnd, HRSRC hResource, int xLocInit, int yLocInit, int widthInit, int heightInit, int numFramesInit) {
	float dpiScaleX = 1.0f;
	float dpiScaleY = 1.0f;
	HDC hdc = GetDC(hWnd);
	dpiScaleX = GetDeviceCaps(hdc, LOGPIXELSX) / 96.0f;
	dpiScaleY = GetDeviceCaps(hdc, LOGPIXELSY) / 96.0f;
	ReleaseDC(hWnd, hdc);

	xLoc = (int)(dpiScaleX * xLocInit);
	yLoc = (int)(dpiScaleY * yLocInit);
	width = (int)(dpiScaleX * widthInit);
	height = (int)(dpiScaleY * heightInit);
	numFrames = numFramesInit;
	numSteps = numFramesInit;
	hBitmap = LoadBitmap(hResource, width, height*numFrames);
	knobValue = 0.0;
	steppedValue = 0;
	framePrev = -1;
	learning = false;
	active = false;
	hovering = false;
	stepped = false;
	steppedValuePrev = -1;
	activePrev = false;
	zeroSnap = false;
	clockwiseHysteresis = false;
	counterClockwiseHysteresis = false;
	hysteresis = 0.0;
	mouseMoveYPrev = -1;
	sensitivity = SENSITIVITY_DEFAULT;
}

knob_t::~knob_t() {
	DeleteObject(hBitmap);
}

void knob_t::hitEdit(int myMouseDownX, int myMouseDownY, int myMouseMoveY) {
	if (myMouseDownX > xLoc && myMouseDownX < xLoc + width) {
		if (myMouseDownY > yLoc && myMouseDownY < yLoc + height) {
			active = true;
			mouseMoveYPrev = myMouseMoveY;
		}
	}
	learning = false;
}

bool knob_t::hitLearn(int myMouseDownX, int myMouseDownY) {
	bool hit = false;
	if (myMouseDownX > xLoc && myMouseDownX < xLoc + width) {
		if (myMouseDownY > yLoc && myMouseDownY < yLoc + height) {
			hit = true;
		}
	}
	if (hit) {
		learning = true;
	}
	else {
		learning = false;
	}
	return learning;
}

void knob_t::hover(int myMouseHoverX, int myMouseHoverY) {
	hovering = false;
	if (myMouseHoverX > xLoc && myMouseHoverX < xLoc + width) {
		if (myMouseHoverY > yLoc && myMouseHoverY < yLoc + height) {
			hovering = true;
		}
	}
}

void knob_t::move(int myMouseMoveY, bool sensitive) {
	float diff = (float)(mouseMoveYPrev - myMouseMoveY);
	float hysteresisAmount = 0.3f;
	if (sensitive) {
		diff /= 5;
		hysteresisAmount /= 5;
	}
	float knobIncr = diff * sensitivity;
	if (numFrames <= 3) {
		knobIncr = diff / 80.0f;
	}
	if (zeroSnap && !stepped) {
		if (knobValue < 0.5 && knobValue + knobIncr >= 0.5) {
			knobValue = 0.5;
			clockwiseHysteresis = true;
			hysteresis = 0;
		}
		else if (knobValue > 0.5 && knobValue + knobIncr <= 0.5) {
			knobValue = 0.5;
			counterClockwiseHysteresis = true;
			hysteresis = 0;
		}
		if (clockwiseHysteresis) {
			if (knobIncr < 0) {
				clockwiseHysteresis = false;
			}
			else if (hysteresis < hysteresisAmount) {
				hysteresis += knobIncr;
			}
			else if (hysteresis >= hysteresisAmount) {
				clockwiseHysteresis = false;
			}
		}
		else if (counterClockwiseHysteresis) {
			if (knobIncr > 0) {
				counterClockwiseHysteresis = false;
			}
			else if (hysteresis < hysteresisAmount) {
				hysteresis -= knobIncr;
			}
			else if (hysteresis >= hysteresisAmount) {
				counterClockwiseHysteresis = false;
			}
		}
		if (!clockwiseHysteresis && !counterClockwiseHysteresis) {
			knobValue += knobIncr;
		}
	}
	else {
		knobValue += knobIncr;
	}
	if (knobValue < 0) {
		knobValue = 0;
	}
	if (knobValue > 1.0) {
		knobValue = 1.0;
	}
	steppedValue = (int)(knobValue*(numSteps - 1) + 0.5);
	if (stepped == true && steppedValue != steppedValuePrev) {
		knobValue = (float)steppedValue / (numSteps - 1);
		steppedValuePrev = steppedValue;
	}
	mouseMoveYPrev = myMouseMoveY;
}

bool knob_t::isDirty(void) {
	int frame = (int)(knobValue*(numFrames - 1) + 0.5);
	if (frame != framePrev) {
		return true;
	}
	return false;
}

void knob_t::overlayControl(HWND hWnd, HDC memDC, BLENDFUNCTION bf) {
	int frame = (int)(knobValue*(numFrames - 1) + 0.5);
	if (stepped == true) {
		frame = (int)(((float)steppedValue / (numSteps - 1))*(numFrames - 1) + 0.5);
	}
	overlayImage(hWnd, memDC, bf, hBitmap, xLoc, yLoc, width, height, frame);
	framePrev = frame;
}
