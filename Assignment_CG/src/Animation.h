//skeleton, animation sequence, interpolates between frames, computing the final bone matrices
#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include "GEMMath.h"

struct Bone
{
	std::string name;
	Matrix4 offset;
	int parentIndex;
};

struct Skeleton
{
	std::vector <Bone > bones;
	Matrix4 globalInverse;
};

struct AnimationFrame
{
	std::vector <Vec3> positions;
	std::vector <Quaternion> rotations;
	std::vector <Vec3> scales;
};

class AnimationSequence
{
public:
	std::vector <AnimationFrame > frames;
	float ticksPerSecond;

	Vec3 interpolate(Vec3 p1, Vec3 p2, float t)
	{
		return ((p1 * (1.0f - t)) + (p2 * t));
	}

	Quaternion interpolate(Quaternion q1, Quaternion q2, float t) 
	{
		return Quaternion::slerp(q1, q2, t);
	}

	float duration() const
	{
		return ((float)frames.size() / ticksPerSecond);
	}

	void calcFrame(float t, int& frame, float& interpolationFact) const
	{
		interpolationFact = t * ticksPerSecond;
		frame = (int)floorf(interpolationFact);
		interpolationFact = interpolationFact - (float)frame;
		frame = std::min(frame, (int)frames.size() - 1);
	}

	int nextFrame(int frame) const
	{
		return std::min(frame + 1, (int)frames.size() - 1);
	}

	Matrix4 interpolateBoneToGlobal(Matrix4* matrices, int baseFrame, float interpolationFact, Skeleton* skeleton, int boneIndex)
	{
		Matrix4 scale = Matrix4::scaling(interpolate(frames[baseFrame].scales[boneIndex],
			frames[nextFrame(baseFrame)].scales[boneIndex], interpolationFact));
		Matrix4 rotation = interpolate(frames[baseFrame].rotations[boneIndex],
			frames[nextFrame(baseFrame)].rotations[boneIndex], interpolationFact).toMatrix();
		Matrix4 translation = Matrix4::translation(interpolate(frames[baseFrame].positions[boneIndex],
			frames[nextFrame(baseFrame)].positions[boneIndex], interpolationFact));
		Matrix4 local = translation * rotation * scale;
		if (skeleton -> bones[boneIndex].parentIndex > -1)
		{
			Matrix4 global = matrices[skeleton -> bones[boneIndex].parentIndex] * local;
			return global;
		}
		return local;
	}
};

class Animation
{
public:
	std::map<std::string, AnimationSequence > animations;
	Skeleton skeleton;

	void calcFrame(std::string name, float t, int& frame, float& interpolationFact) {
		animations[name].calcFrame(t, frame, interpolationFact);
	}

	Matrix4 interpolateBoneToGlobal(std::string name, Matrix4* matrices, int baseFrame, float
		interpolationFact, int boneIndex) {
		return animations[name].interpolateBoneToGlobal(matrices, baseFrame,
			interpolationFact, &skeleton, boneIndex);
	}

	int bonesSize() const
	{
		return (int)skeleton.bones.size();
	}

	void calcFinalTransforms(Matrix4* matrices)
	{
		for (int i = 0; i < bonesSize(); i++)
		{
			matrices[i] = matrices[i] * skeleton.bones[i].offset * skeleton.globalInverse;
		}
	}
};

class AnimationInstance
{
public:
	Animation* animation;
	std::string currentAnimation;
	float t;
	Matrix4 matrices[256];

	void resetAnimationTime()
	{
		t = 0;
	}

	bool animationFinished()
	{
		if (t > animation -> animations[currentAnimation].duration())
		{
			return true;
		}
		return false;
	}

	void update(std::string name, float dt) {
		if (name == currentAnimation) {
			t += dt;
		}
		else 
		{
			currentAnimation = name; t = 0;
		}
		if (animationFinished() == true) { resetAnimationTime(); }
		int frame = 0;
		float interpolationFact = 0;
		animation -> calcFrame(name, t, frame, interpolationFact);
		for (int i = 0; i < animation ->bonesSize(); i++)
		{
			matrices[i] = animation -> interpolateBoneToGlobal(name, matrices, frame, interpolationFact, i);
		}
		animation -> calcFinalTransforms(matrices);
	}
};
