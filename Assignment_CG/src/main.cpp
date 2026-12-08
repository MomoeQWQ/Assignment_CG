#define STB_IMAGE_IMPLEMENTATION
#include "Window.h"
#include "Core.h"
#include "PSOManager.h"
#include "Shaders.h"
#include "ConstantBuffer.h"
#include "Mesh.h"
#include "Timer.h"
#include "Camera.h"
#include "Animation.h"
#include "AnimatedModel.h"
#include "TRexController.h"
#include <numbers>
#include <string>

struct staticMeshBuffer
{
	Matrix4 W;
	Matrix4 VP;
};

struct animatedMeshBuffer
{
	Matrix4 W;
	Matrix4 VP;
	Matrix4 bones[256];
};

//main loop
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow) 
{
	Window w;
	w.initialization(800, 600, "Assignment_CG");
	ShowCursor(FALSE);

	Core core;
	core.init(w.hwnd, 800, 600);

	TextureManager textureManager;

	Mesh mesh;
	Plane plane;
	plane.init(&core, mesh);
	StaticMesh staticMesh;
	staticMesh.load(&core, "Models/acacia_003.gem",&textureManager);

	Shader shader;
	shader.load("src/shader/static_vs.txt", "src/shader/static_ps.txt");

	PSOManager psos;
	psos.createPSO(&core, "StaticModel", shader.vertexShader, shader.pixelShader, mesh.inputLayoutDesc);

	shader.load("src/shader/animated_vs.txt", "src/shader/static_ps.txt");
	psos.createPSO(&core, "AnimatedModel", shader.vertexShader, shader.pixelShader, getAnimatedLayout());

	ConstantBuffer cb;
	cb.init(&core, sizeof(staticMeshBuffer), 2);

	ConstantBuffer cb_anim;
	cb_anim.init(&core, sizeof(animatedMeshBuffer), 2);

	staticMeshBuffer data;
	animatedMeshBuffer animData;

	Timer timer;
	Camera camera;

	//set up camera
	Matrix4 p = Matrix4::perspective(std::numbers::pi_v<float>*45.0f / 180.0f, 800.0f / 600.0f, 0.1f, 1000.0f);
	Matrix4 v = Matrix4::lookAt(Vec3(11.0f, 5.0f, 11.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	Matrix4 world = Matrix4::scaling(Vec3(0.01f, 0.01f, 0.01f));
	Matrix4 T = Matrix4::translation(Vec3(5, 0, 0))* Matrix4::scaling(Vec3(0.01f, 0.01f, 0.01f));

	D3D12_GPU_VIRTUAL_ADDRESS gpuAddress{};

	textureManager.load(&core, "Models/Textures/Textures1_alb.png");

	AnimatedModel animatedModel;
	animatedModel.load(&core, "Models/TRex.gem", &textureManager);

	TRexController trex;
	trex.anim.animation = &animatedModel.animation;
	trex.position = Vec3(0, 0, 30);

	bool fWasDown = false;

	while(1)
	{
		w.processMessages();
		core.beginFrame();
		cb.reset();
		cb_anim.reset();
		
		//refresh dt
		float dt = timer.dt();
		camera.update(w, dt);

		//draw
		core.beginRenderPass();
		psos.bind(&core, "StaticModel");
		
		data.W = Matrix4();

		data.VP = p * camera.getView();
		gpuAddress = cb.update(&data, sizeof(data), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		textureManager.bind(core, "Models/Textures/Textures1_alb.png");
		mesh.draw(core);

		data.W = world;
		gpuAddress = cb.update(&data, sizeof(data), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		staticMesh.draw(core,&textureManager);

		trex.update(dt, camera);
		psos.bind(&core, "AnimatedModel");
		animData.W = trex.getWorld();
		animData.VP = p * camera.getView();
		memcpy(animData.bones, trex.anim.matrices, sizeof(animData.bones));
		gpuAddress = cb_anim.update(&animData, sizeof(animData), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		animatedModel.draw(core, &textureManager);

		SetWindowTextA(w.hwnd, ("HP: " + std::to_string(camera.hp) + " T-Rex HP: " + std::to_string(trex.hp)).c_str());

		core.finishFrame();

		if(w.keys[VK_ESCAPE])
		{
			break;
		}

		if (w.keys['F'] && !fWasDown)
		{
			trex.takeHit(camera.position);
		}

		fWasDown = w.keys['F'];
	}
}