//loads skinned mesh, its animations and textures
#pragma once
#include <vector>
#include <string>
#include "Animation.h"
#include "Mesh.h"
#include "GEMLoader.h"
#include "Core.h"
#include "Texture.h"

class AnimatedModel
{
public:
	std::vector <Mesh> meshes;
	Animation animation;
	std::vector<std::string> textureFilenames;

	void load(Core* core, const std::string& filename, TextureManager* textures)
	{
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemanimation;
		loader.load(filename, gemmeshes, gemanimation);
		for (int i = 0; i < gemmeshes.size(); i++) {
			Mesh mesh;
			std::vector <ANIMATED_VERTEX > vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++) {
				ANIMATED_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
				vertices.push_back(v);
			}
			mesh.init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);

			//textures
			std::string str = gemmeshes[i].material.find("albedo").getValue();
			textureFilenames.push_back(str);
			textures->load(core, str);

			std::string nh = str;
			nh.replace(nh.find("_alb"), 4, "_nh");
			textures->load(core, nh, DXGI_FORMAT_R8G8B8A8_UNORM);
		}

		//bones
		for (int i = 0; i < gemanimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone);
		}

		//animations
		for (int i = 0; i < gemanimation.animations.size(); i++)
		{
			std::string name = gemanimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemanimation.animations[i].frames.size(); n++)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemanimation.animations[i].frames[n].positions.size(); index++)
				{
					Vec3 p;
					Quaternion q;
					Vec3 s;
					memcpy(&p, &gemanimation.animations[i].frames[n].positions[index], sizeof(Vec3));
					frame.positions.push_back(p);
					memcpy(&q, &gemanimation.animations[i].frames[n].rotations[index], sizeof(Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemanimation.animations[i].frames[n].scales[index], sizeof(Vec3));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			animation.animations.insert({ name, aseq });
		}
	}

	void draw(Core& core, TextureManager* textures)
	{
		for (int i = 0; i < meshes.size(); i++)
		{
			textures->bind(core, textureFilenames[i]);
			meshes[i].draw(core);
		}
	}
};