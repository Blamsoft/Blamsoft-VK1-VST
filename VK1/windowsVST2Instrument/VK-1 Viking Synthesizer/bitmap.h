HBITMAP LoadBitmap(HRSRC hResource, int width, int height);
void overlayImage(HWND mHwnd, HDC memDC, BLENDFUNCTION bf, HBITMAP hBitmap, int xLoc, int yLoc, int width, int height, int frame);