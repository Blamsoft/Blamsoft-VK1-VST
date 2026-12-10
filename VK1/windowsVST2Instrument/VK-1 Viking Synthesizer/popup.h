class popup_t {
private:
	HMENU hPopupMenu;
public:
	int xLoc;
	int yLoc;
	int width;
	int height;
	char **menuItems;
	int numMenuItems;
	int selectedItem;
	bool learning;
	bool active;
	bool hovering;
	void hitEdit(HWND hWnd, int myMouseDownX, int myMouseDownY);
	bool hitLearn(int myMouseDownX, int myMouseDownY);
	void hover(int myMouseHoverX, int myMouseHoverY);
	void overlayControl(HWND hWnd, HDC memDC);
	void setMenuItem(int item, const char *text);
	popup_t(HWND hWnd, int xLocInit, int yLocInit, int widthInit, int heightInit, int numMenuItemsInit);
	~popup_t();
};

