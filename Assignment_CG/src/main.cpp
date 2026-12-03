#include "Window.h"
#include "Core.h"

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow) 
{
	Window w;
	w.initialization(800, 600, "Assignment_CG");
	Core core;
	core.init(w.hwnd, 800, 600);

	while(1)
	{
		w.processMessages();

		core.beginFrame();
		core.beginRenderPass();
		core.finishFrame();

		if(w.keys[VK_ESCAPE])
		{
			break;
		}
	}
}