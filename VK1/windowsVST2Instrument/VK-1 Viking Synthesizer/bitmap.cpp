#include <windows.h>
#include <gdiplus.h>
#include "bitmap.h"

extern void *hInstance;

HBITMAP LoadBitmap(HRSRC hResource, int width, int height) {
	if (!hResource)
		return false;
	DWORD imageSize = ::SizeofResource((HINSTANCE)hInstance, hResource);
	if (!imageSize)
		return false;
	const void* pResourceData = ::LockResource(::LoadResource((HINSTANCE)hInstance, hResource));
	if (!pResourceData)
		return false;
	void* hBuffer = ::GlobalAlloc(GMEM_MOVEABLE, imageSize);
	if (hBuffer) {
		void* pBuffer = ::GlobalLock(hBuffer);
		if (pBuffer) {
			CopyMemory(pBuffer, pResourceData, imageSize);
			IStream* pStream = NULL;
			if (::CreateStreamOnHGlobal(hBuffer, FALSE, &pStream) == S_OK) {
				Gdiplus::Bitmap *streamBitmap = Gdiplus::Bitmap::FromStream(pStream);
				if (streamBitmap) {
					if (streamBitmap->GetLastStatus() == Gdiplus::Ok) {
						Gdiplus::Bitmap *resizedBitmap = new Gdiplus::Bitmap(width, height, PixelFormat32bppPARGB);
						Gdiplus::Graphics graphics(resizedBitmap);
						graphics.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
						graphics.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
						graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeNone);
						graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
						graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
						graphics.Clear(Gdiplus::Color::Transparent);
						Gdiplus::Rect destRect(0, 0, width, height);
						graphics.DrawImage(streamBitmap, destRect);
						HBITMAP hbm = NULL;
						resizedBitmap->GetHBITMAP(NULL, &hbm);
						DeleteObject(resizedBitmap);
						return hbm;
					}
					DeleteObject(streamBitmap);
				}
				pStream->Release();
			}
			::GlobalUnlock(hBuffer);
		}
		::GlobalFree(hBuffer);
		hBuffer = NULL;
	}
	return NULL;
}

void overlayImage(HWND mHwnd, HDC memDC, BLENDFUNCTION bf, HBITMAP hBitmap, int xLoc, int yLoc, int width, int height, int frame) {
	HDC tmpDC = CreateCompatibleDC(memDC);
	HANDLE handle = SelectObject(tmpDC, hBitmap);
	AlphaBlend(memDC, xLoc, yLoc, width, height, tmpDC, 0, height*frame, width, height, bf);
	SelectObject(tmpDC, handle);
	DeleteDC(tmpDC);
}