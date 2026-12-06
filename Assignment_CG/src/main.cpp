#include "Window.h"
#include "Core.h"
#include "PSOManager.h"
#include "Shaders.h"
#include "ConstantBuffer.h"
#include "Mesh.h"
#include <numbers>

struct staticMeshBuffer
{
	Matrix4 W;
	Matrix4 VP;
};

//main loop
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow) 
{
	Window w;
	w.initialization(800, 600, "Assignment_CG");

	Core core;
	core.init(w.hwnd, 800, 600);

	Shader shader;
	shader.load();

	Mesh mesh;
	Plane plane;
	plane.init(&core, mesh);

	PSOManager psos;
	psos.createPSO(&core, "StaticModel", shader.vertexShader, shader.pixelShader, mesh.inputLayoutDesc);

	ConstantBuffer cb;
	cb.init(&core, sizeof(staticMeshBuffer), 2);

	staticMeshBuffer data;

	//set up camera
	Matrix4 p = Matrix4::perspective(std::numbers::pi_v<float>*45.0f / 180.0f, 800.0f / 600.0f, 0.1f, 1000.0f);
	Matrix4 v = Matrix4::lookAt(Vec3(11.0f, 5.0f, 11.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));

	while(1)
	{
		w.processMessages();
		core.beginFrame();
		
		//draw
		core.beginRenderPass();
		psos.bind(&core, "StaticModel");
		
		data.VP = p * v;
		cb.update(&data, sizeof(data), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, cb.getGPUAddress(core.swapchain->GetCurrentBackBufferIndex()));
		
		mesh.draw(core);
		core.finishFrame();

		if(w.keys[VK_ESCAPE])
		{
			break;
		}
	}
}