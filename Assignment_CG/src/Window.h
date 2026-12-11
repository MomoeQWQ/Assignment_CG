//Create Win32 window, keyboard and mouse input
#pragma once
#define NOMINMAX
#include <Windows.h>
#include <string>

class Window
{
public:
	HWND hwnd;
	HINSTANCE hinstance;
	int width;
	int height;
	std::string name;
	bool keys[256]{};
	int mousex;
	int mousey;
	bool mouseButtons[3]{};

	void initialization(int window_width, int window_height, std::string window_name);
	void updateMouse(int x, int y);
	void processMessages();

private:
	const int window_x = 0;
	const int window_y = 0;
};