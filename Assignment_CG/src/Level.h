//data-driven level file, creates instance transforms(world matrices), instance buffers and colliders
#pragma once
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <numbers>
#include <random>
#include <algorithm>
#include "Mesh.h"
#include "Core.h"
#include "Texture.h"
#include "Collision.h"

struct InstanceBuffer
{
	ID3D12Resource* buffer;
	D3D12_VERTEX_BUFFER_VIEW view;
	unsigned int count;
};

class Level 
{
public:
	std::map<std::string, StaticMesh*> meshes;
	std::map<std::string, std::vector<Matrix4>> instances;
	std::map<std::string, InstanceBuffer> instanceBuffers;
	std::vector<Vec3> trexSpawns;
	std::vector<Matrix4> grassWorlds;
	std::vector<Matrix4> colliderWorlds;
	Vec3 playerStart;
	InstanceBuffer grassBuffer;
	InstanceBuffer colliderBuffer;
	std::vector<AABB> colliders;

	InstanceBuffer makeInstanceBuffer(Core* core, const std::vector<Matrix4>& worlds) 
	{
		HRESULT hr;
		D3D12_HEAP_PROPERTIES heapprops{};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = worlds.size() * sizeof(Matrix4);
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		InstanceBuffer ib{};
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc, D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&ib.buffer));
		core->uploadResource(ib.buffer, worlds.data(), worlds.size() * sizeof(Matrix4), D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		ib.view.BufferLocation = ib.buffer->GetGPUVirtualAddress();
		ib.view.StrideInBytes = sizeof(Matrix4);
		ib.view.SizeInBytes = worlds.size() * sizeof(Matrix4);
		ib.count = (unsigned int)worlds.size();
		return ib;
	}

	void createInstanceBuffers(Core* core) 
	{
		for (auto& [name, worlds] : instances)
		{
			instanceBuffers[name] = makeInstanceBuffer(core,worlds);
		}
		if (grassWorlds.size() != 0) 
		{
			grassBuffer = makeInstanceBuffer(core, grassWorlds);
		}
	}

	void ensureLoaded(Core* core, TextureManager* tm, const std::string& model)
	{
		if (meshes.find(model) == meshes.end())
		{
			auto meshptr = new StaticMesh;
			meshptr->load(core, model, tm);
			meshes[model] = meshptr;
		}
	}
	
	void createColliders(Core* core) 
	{
		for (auto& [name, worlds] : instances) 
		{
			const AABB& b = meshes[name]->trunkBox;
			for (const Matrix4& world : worlds) 
			{
				AABB box;
				box.expand(world.mulPoint(Vec3(b.min.x, b.min.y, b.min.z)));
				box.expand(world.mulPoint(Vec3(b.max.x, b.min.y, b.min.z)));
				box.expand(world.mulPoint(Vec3(b.min.x, b.max.y, b.min.z)));
				box.expand(world.mulPoint(Vec3(b.max.x, b.max.y, b.min.z)));
				box.expand(world.mulPoint(Vec3(b.min.x, b.min.y, b.max.z)));
				box.expand(world.mulPoint(Vec3(b.max.x, b.min.y, b.max.z)));
				box.expand(world.mulPoint(Vec3(b.min.x, b.max.y, b.max.z)));
				box.expand(world.mulPoint(Vec3(b.max.x, b.max.y, b.max.z)));
				colliders.push_back(box);
				Vec3 centre = (box.min + box.max) * 0.5f;
				Vec3 size = box.max - box.min;
				Matrix4 m = Matrix4::translation(centre) * Matrix4::scaling(size);
				colliderWorlds.push_back(m);
			}
		}
		colliderBuffer = makeInstanceBuffer(core, colliderWorlds);
	}

	void load(Core* core, TextureManager* tm, const std::string& filename) 
	{
		std::ifstream file(filename);
		std::string line;
		while (std::getline(file, line)) 
		{
			if(line.empty() || line[0] == '#')
			{
				continue;
			}
			std::istringstream ss(line);
			std::string type;
			std::string model;
			float x, y, z, rot, s;
			float count, radius, minScale, maxScale, clear;
			ss >> type;

			if (type == "static")
			{
				ss >> model >> x >> y >> z >> rot >> s;
				ensureLoaded(core, tm, model);

				//World
				Matrix4 S = Matrix4::scaling(Vec3(s, s, s));
				Matrix4 R = Matrix4::rotateY(rot * std::numbers::pi_v<float> / 180.0f);
				Matrix4 T = Matrix4::translation(Vec3(x, y, z));
				Matrix4 world = T * R * S;

				instances[model].push_back(world);
			}
			else if (type == "trex") 
			{
				ss >> model >> x >> y >> z;
				trexSpawns.push_back(Vec3(x, y, z));
			}
			else if (type == "player") 
			{
				ss >> x >> y >> z;
				playerStart = Vec3(x, y, z);
			}
			else if (type == "forest") 
			{
				ss >> model >> count >> radius >> minScale >> maxScale >> clear;
				ensureLoaded(core, tm, model);
				std::mt19937 rng(42);
				std::uniform_real_distribution<float> posDist(-radius, radius);
				std::uniform_real_distribution<float> rotDist(0.0f, 360.0f);
				std::uniform_real_distribution<float> scaleDist(minScale, maxScale);
				for (int i = 0;i < count;i++) 
				{
					float x = posDist(rng);
					float z = posDist(rng);
					float rot = rotDist(rng);
					float s = scaleDist(rng);
					// a spare space
					if (x * x + z * z < clear * clear)
					{
						continue;
					}
					Matrix4 S = Matrix4::scaling(Vec3(s, s, s));
					Matrix4 R = Matrix4::rotateY(rot * std::numbers::pi_v<float> / 180.0f);
					Matrix4 T = Matrix4::translation(Vec3(x, 0, z));
					Matrix4 world = T * R * S;
					instances[model].push_back(world);
				}
			}
			else if (type == "grass") 
			{
				ss >> count >> radius >> minScale >> maxScale;
				std::mt19937 rng(7);
				std::uniform_real_distribution<float> posDist(-radius, radius);
				std::uniform_real_distribution<float> rotDist(0.0f, 360.0f);
				std::uniform_real_distribution<float> scaleDist(minScale, maxScale);
				for (int i = 0;i < count;i++)
				{
					float x = posDist(rng);
					float z = posDist(rng);
					float rot = rotDist(rng);
					float s = scaleDist(rng);
					Matrix4 S = Matrix4::scaling(Vec3(s, s, s));
					Matrix4 R = Matrix4::rotateY(rot * std::numbers::pi_v<float> / 180.0f);
					Matrix4 T = Matrix4::translation(Vec3(x, 0, z));
					Matrix4 world = T * R * S;
					grassWorlds.push_back(world);
				}
			}
		}
		createInstanceBuffers(core);
		createColliders(core);
	}

	AABB playerBox(const Vec3& pos) 
	{
		AABB temp;
		temp.min = Vec3(pos.x - 0.4f, pos.y - 2.0f, pos.z - 0.4f);
		temp.max = Vec3(pos.x + 0.4f, pos.y, pos.z + 0.4f);
		return temp;
	}

	void collide(Vec3& pos) 
	{
		AABB player = playerBox(pos);
		for (const AABB& c : colliders) 
		{
			if (!player.intersects(c)) 
			{
				continue;
			}
			float overlapX = std::min(player.max.x, c.max.x) - std::max(player.min.x, c.min.x);
			float overlapZ = std::min(player.max.z, c.max.z) - std::max(player.min.z, c.min.z);
			float centerX = (c.min.x + c.max.x) * 0.5f;
			float centerZ = (c.min.z + c.max.z) * 0.5f;
			if (overlapX < overlapZ) 
			{
				if (pos.x < centerX) 
				{
					pos.x -= overlapX;
				}
				else 
				{
					pos.x += overlapX;
				}
			}
			else 
			{
				if (pos.z < centerZ)
				{
					pos.z -= overlapZ;
				}
				else
				{
					pos.z += overlapZ;
				}
			}
			player = playerBox(pos);
		}
	}
};