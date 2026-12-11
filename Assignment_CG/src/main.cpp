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
#include "Level.h"
#include <numbers>
#include <string>

constexpr int WIDTH = 800, HEIGHT = 600;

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

struct grassBuffer 
{
	Matrix4 W;
	Matrix4 VP;
	float time;
	float pad[3];
};

struct lightingBuffer 
{
	Vec3 lightDir;
	float pad0;
	Vec3 lightColour;
	float pad1;
	Vec3 cameraPos;
	float pad2;
	Vec3 fogColour;
	float fogDensity;
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow) 
{
	Window w;
	w.initialization(WIDTH, HEIGHT, "Assignment_CG");
	ShowCursor(FALSE);

	Core core;
	core.init(w.hwnd, WIDTH, HEIGHT);

	TextureManager textureManager;

	//Meshes
	Mesh groundMesh;
	Plane plane;
	plane.init(&core, groundMesh);

	Mesh grassMesh;
	GrassQuad grass;
	grass.init(&core, grassMesh);
	
	Level level;
	level.load(&core, &textureManager, "level.txt");

	Mesh skyMesh;
	Sphere sphere;
	sphere.init(&core, skyMesh, 16, 32, 500.0f);

	Mesh cubeMesh;
	Cube cube;
	cube.init(&core, cubeMesh);

	//Shader and PSO
	Shader shader;
	PSOManager psos;
	shader.load("src/shader/static_vs.txt", "src/shader/static_ps.txt");
	psos.createPSO(&core, "StaticModel", shader.vertexShader, shader.pixelShader, groundMesh.inputLayoutDesc);
	shader.load("src/shader/static_instanced_vs.txt", "src/shader/static_ps.txt");
	psos.createPSO(&core, "StaticInstanced", shader.vertexShader, shader.pixelShader, getInstancedLayout());
	shader.load("src/shader/animated_vs.txt", "src/shader/static_ps.txt");
	psos.createPSO(&core, "AnimatedModel", shader.vertexShader, shader.pixelShader, getAnimatedLayout());
	shader.load("src/shader/animated_vs.txt", "src/shader/animated_ps.txt");
	psos.createPSO(&core, "AnimatedNormal", shader.vertexShader, shader.pixelShader, getAnimatedLayout());
	shader.load("src/shader/grass_vs.txt", "src/shader/grass_ps.txt");
	psos.createPSO(&core, "Grass", shader.vertexShader, shader.pixelShader, getInstancedLayout());
	shader.load("src/shader/static_vs.txt", "src/shader/ground_ps.txt");
	psos.createPSO(&core, "Ground", shader.vertexShader, shader.pixelShader, groundMesh.inputLayoutDesc);
	shader.load("src/shader/static_vs.txt", "src/shader/sky_ps.txt");
	psos.createPSO(&core, "Sky", shader.vertexShader, shader.pixelShader, groundMesh.inputLayoutDesc);
	shader.load("src/shader/static_instanced_vs.txt", "src/shader/debug_ps.txt");
	psos.createPSO(&core, "Debug", shader.vertexShader, shader.pixelShader, getInstancedLayout(), D3D12_FILL_MODE_WIREFRAME);

	//Constant Buffer and set Data
	ConstantBuffer cb;
	cb.init(&core, sizeof(staticMeshBuffer), 2);

	ConstantBuffer cb_anim;
	cb_anim.init(&core, sizeof(animatedMeshBuffer), 2);

	ConstantBuffer cb_light;
	cb_light.init(&core, sizeof(lightingBuffer), 2);

	staticMeshBuffer staticData;
	animatedMeshBuffer animData;
	grassBuffer grassData;
	lightingBuffer lightingData;
	lightingData.lightDir = Vec3(-0.95f, 0.31f, 0.0f);
	lightingData.lightColour = Vec3(6.0f, 5.6f, 5.0f);
	lightingData.fogColour = Vec3(0.42f, 0.46f, 0.47f);
	lightingData.fogDensity = 0.012f;

	//Timer and Camera
	Timer timer;
	Camera camera;

	//Set up camera
	camera.position = level.playerStart;
	Matrix4 p = Matrix4::perspective(std::numbers::pi_v<float>*45.0f / 180.0f, (float)WIDTH / HEIGHT, 0.1f, 1000.0f);

	//loading
	D3D12_GPU_VIRTUAL_ADDRESS gpuAddress{};

	textureManager.load(&core, "Models/Textures/ground_alb.png");
	textureManager.load(&core, "Models/Textures/ground_nh.png", DXGI_FORMAT_R8G8B8A8_UNORM);
	textureManager.load(&core, "Models/Textures/grass_alb.png");
	textureManager.load(&core, "Models/Textures/sky.jpg");

	AnimatedModel animatedModel;
	animatedModel.load(&core, "Models/TRex.gem", &textureManager);

	std::vector<TRexController> trexes;
	for (auto& spawn : level.trexSpawns) 
	{
		TRexController t;
		t.anim.animation = &animatedModel.animation;
		t.position = spawn;
		trexes.push_back(t);
	}

	//logic paras
	bool fWasDown = false;
	bool iWasDown = false;
	bool nWasDown = false;
	bool bWasDown = false;
	bool useInstancing = true;
	bool useNormalMap = true;
	bool showBoxes = false;
	int frameCount{};
	float fpsTimer{}, dt{}, fps{};
	float totalTime{};

	//main loop
	while(1)
	{
		w.processMessages();
		core.beginFrame();
		cb.reset();
		cb_anim.reset();
		cb_light.reset();
		
		//refresh dt
		dt = timer.dt();
		totalTime += dt;
		camera.update(w, dt);
		level.collide(camera.position);

		//draw ground
		core.beginRenderPass();
		lightingData.cameraPos = camera.position;
		gpuAddress = cb_light.update(&lightingData, sizeof(lightingData), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(1, gpuAddress);
		if(useNormalMap)
		{
			psos.bind(&core, "Ground");
		}
		else{ psos.bind(&core, "StaticModel"); }
		
		staticData.W = Matrix4();
		staticData.VP = p * camera.getView();
		gpuAddress = cb.update(&staticData, sizeof(staticData), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		textureManager.bind(core, "Models/Textures/ground_alb.png");
		groundMesh.draw(core);

		//draw static meshes (optional instancing trees)
		if(useInstancing)
		{
			psos.bind(&core, "StaticInstanced");
			for (auto& [name, ib] : level.instanceBuffers)
			{
				level.meshes[name]->drawInstanced(core, ib.view, ib.count, &textureManager);
			}
		}
		else 
		{
			psos.bind(&core, "StaticModel");
			for (auto& [name, worlds] : level.instances)
			{
				StaticMesh* m = level.meshes[name];
				for (const Matrix4& world : worlds)
				{
					staticData.W = world;
					gpuAddress = cb.update(&staticData, sizeof(staticData), core.swapchain->GetCurrentBackBufferIndex());
					core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
					m->draw(core, &textureManager);
				}
			}
		}

		//draw boxes(Debug)
		if (showBoxes) 
		{
			psos.bind(&core, "Debug");
			cubeMesh.drawInstanced(core, level.colliderBuffer.view, level.colliderBuffer.count);
		}
		
		//draw grass
		grassData.VP = p * camera.getView();
		grassData.time = totalTime;
		gpuAddress = cb.update(&grassData, sizeof(grassData), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		psos.bind(&core, "Grass");
		textureManager.bind(core, "Models/Textures/grass_alb.png");
		grassMesh.drawInstanced(core, level.grassBuffer.view, level.grassBuffer.count);

		//draw TRex(animated)
		int n{ 0 };
		//all TRexes share one PSO
		if (useNormalMap) 
		{
			psos.bind(&core, "AnimatedNormal");
		}
		else
		{
			psos.bind(&core, "AnimatedModel");
		}
		
		animData.VP = p * camera.getView();
		for (auto& t : trexes) 
		{
			t.update(dt, camera);
			animData.W = t.getWorld();
			memcpy(animData.bones, t.anim.matrices, sizeof(animData.bones));
			gpuAddress = cb_anim.update(&animData, sizeof(animData), core.swapchain->GetCurrentBackBufferIndex());
			core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
			animatedModel.draw(core, &textureManager);
			if (t.state != TRexController::TRexState::Dead)
				n++;
		}

		//draw sky
		psos.bind(&core, "Sky");
		staticData.W = Matrix4::translation(camera.position);
		staticData.VP = p * camera.getView();
		gpuAddress = cb.update(&staticData, sizeof(staticData), core.swapchain->GetCurrentBackBufferIndex());
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, gpuAddress);
		textureManager.bind(core, "Models/Textures/sky.jpg");
		skyMesh.draw(core);

		//fps and window text
		frameCount++;
		fpsTimer += dt;
		if(fpsTimer >= 0.5f)
		{
			fps = frameCount / fpsTimer;
			fpsTimer = 0.0f;
			frameCount = 0;
		}
		std::string result{};
		if (camera.hp <= 0)
			result = "YOU LOSE | ";
		else if (n == 0)
			result = "YOU WIN | ";
		SetWindowTextA(w.hwnd, (result + " HP: " + std::to_string(camera.hp) + " | T-Rex num: " + std::to_string(n) + " / " + std::to_string(trexes.size()) 
			+ " | " + std::to_string((int)fps) + " FPS " + std::to_string(1000.0f / fps) + " ms " +
			" | [I]nst " + (useInstancing ? "On" : "Off") + 
			" | [N]ormal " + (useNormalMap ? "On" : "Off") +
			" | [B]ox " + (showBoxes ? "On" : "Off") + " [F] attack").c_str());

		core.finishFrame();

		//check input and react
		if(w.keys[VK_ESCAPE])
		{
			break;
		}

		if (w.keys['F'] && !fWasDown)
		{
			for (auto& t : trexes)
			{ 
				t.takeHit(camera.position); 
			}
		}

		if (w.keys['I'] && !iWasDown)
		{
			useInstancing = !useInstancing;
		}

		if (w.keys['N'] && !nWasDown)
		{
			useNormalMap = !useNormalMap;
		}

		if (w.keys['B'] && !bWasDown)
		{
			showBoxes = !showBoxes;
		}

		fWasDown = w.keys['F'];
		iWasDown = w.keys['I'];
		nWasDown = w.keys['N'];
		bWasDown = w.keys['B'];
	}
}