#include <stdio.h>
#include <windows.h>
#include "popup.h"

popup_t::popup_t(HWND hWnd, int xLocInit, int yLocInit, int widthInit, int heightInit, int numMenuItemsInit) {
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
	numMenuItems = numMenuItemsInit;
	selectedItem = 1;
	menuItems = new char*[numMenuItems];
	for (int i = 0; i < numMenuItems; i++) {
		menuItems[i] = new char[80];
		sprintf(menuItems[i], "Test %d", i);
	}
	learning = false;
	active = false;
	hovering = false;
}

popup_t::~popup_t() {
	for (int i = 0; i < numMenuItems; i++) {
		delete[] menuItems[i];
	}
	delete[] menuItems;
}

void popup_t::setMenuItem(int item, const char *text) {
	sprintf(menuItems[item], "%s", text);
}

void popup_t::hitEdit(HWND hWnd, int myMouseDownX, int myMouseDownY) {
	bool hit = false;
	if (myMouseDownX > xLoc && myMouseDownX < xLoc + width) {
		if (myMouseDownY > yLoc && myMouseDownY < yLoc + height) {
			hit = true;
			if (active) {
				DestroyMenu(hPopupMenu);
				active = false;
			}
			else {
				active = true;
				hPopupMenu = CreatePopupMenu();
				for (int i = numMenuItems - 1; i >= 0; i--) {
					InsertMenu(hPopupMenu, 0, MF_BYPOSITION | MF_STRING, i, menuItems[i]);
				}
				CheckMenuItem(hPopupMenu, selectedItem, MF_CHECKED);
				SetForegroundWindow(hWnd);
				POINT pt;
				pt.x = xLoc;
				pt.y = yLoc;
				ClientToScreen(hWnd, &pt);
				TrackPopupMenu(hPopupMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, hWnd, NULL);
			}
		}
	}
	if (!hit) {
		active = false;
	}
	learning = false;
}

bool popup_t::hitLearn(int myMouseDownX, int myMouseDownY) {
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

void popup_t::hover(int myMouseHoverX, int myMouseHoverY) {
	hovering = false;
	if (myMouseHoverX > xLoc && myMouseHoverX < xLoc + width) {
		if (myMouseHoverY > yLoc && myMouseHoverY < yLoc + height) {
			hovering = true;
		}
	}
}

void popup_t::overlayControl(HWND hWnd, HDC memDC) {
	RECT rect;
	rect.left = xLoc;
	rect.right = xLoc + width;
	rect.top = yLoc;
	rect.bottom = yLoc + height;

	float dpiScaleX = 1.0f;
	float dpiScaleY = 1.0f;
	HDC hdc = GetDC(hWnd);
	dpiScaleX = GetDeviceCaps(hdc, LOGPIXELSX) / 96.0f;
	dpiScaleY = GetDeviceCaps(hdc, LOGPIXELSY) / 96.0f;
	ReleaseDC(hWnd, hdc);

	HFONT hFont = CreateFont((int)(dpiScaleY*14), (int)(dpiScaleX*6), 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH, TEXT("Consolas"));
	SelectObject(memDC, hFont);
	SetTextColor(memDC, RGB(0, 0, 0));
	SetBkMode(memDC, TRANSPARENT);

	//SelectObject(memDC, GetStockObject(WHITE_BRUSH));
	//Rectangle(memDC, rect.left, rect.top, rect.right, rect.bottom);
	//SelectObject(memDC, GetStockObject(NULL_BRUSH));

	DrawText(memDC, menuItems[selectedItem], -1, &rect, DT_SINGLELINE | DT_NOCLIP | DT_CENTER | DT_VCENTER);
	DeleteObject(hFont);
}
