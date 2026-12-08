#pragma once
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <numbers>
#include "Mesh.h"
#include "Core.h"
#include "Texture.h"

class Level 
{
public:
	std::map<std::string, StaticMesh*> meshes;
	std::map<std::string, std::vector<Matrix4>> instances;
	std::vector<Vec3> trexSpawns;
	Vec3 playerStart;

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
			ss >> type;

			if (type == "static")
			{
				ss >> model >> x >> y >> z >> rot >> s;
				if (meshes.find(model) == meshes.end())
				{
					auto meshptr = new StaticMesh;
					meshptr->load(core, model, tm);
					meshes[model] = meshptr;
				}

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
		}
	}
};