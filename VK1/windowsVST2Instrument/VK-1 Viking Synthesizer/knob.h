#define SENSITIVITY_DEFAULT 0.006f

class knob_t {
private:
	HBITMAP hBitmap;
	int numFrames;
	int mouseMoveYPrev;
	int framePrev;
	int steppedValuePrev;
	bool activePrev;
	bool clockwiseHysteresis;
	bool counterClockwiseHysteresis;
	float hysteresis;
public:
	float sensitivity;
	bool zeroSnap;
	float knobValue;
	int numSteps;
	bool stepped;
	int steppedValue;
	int xLoc;
	int yLoc;
	int width;
	int height;
	bool learning;
	bool active;
	bool hovering;
	void hitEdit(int myMouseDownX, int myMouseDownY, int myMouseMoveY);
	bool hitLearn(int myMouseDownX, int myMouseDownY);
	void hover(int myMouseHoverX, int myMouseHoverY);
	bool isDirty(void);
	void move(int myMouseMoveY, bool sensitive);
	void overlayControl(HWND hWnd, HDC memDC, BLENDFUNCTION bf);
	knob_t(HWND hWnd, HRSRC hResource, int xLocInit, int yLocInit, int widthInit, int heightInit, int numFramesInit);
	~knob_t();
};

