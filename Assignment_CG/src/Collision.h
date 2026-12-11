//axis-aligned bounding box(AABB), provides expand and inersection test
//a simple one, in this project only used in the collision between Player and Trees
#pragma once
#include "GEMMath.h"

struct AABB 
{
	Vec3 min{ 1e9,1e9,1e9 };
	Vec3 max{ -1e9, -1e9,-1e9 };

	void expand(const Vec3& p) 
	{
		min = Vec3::Min(min, p);
		max = Vec3::Max(max, p);
	}

	bool intersects(const AABB& o) const 
	{
		if (min.x <= o.max.x && max.x >= o.min.x &&
			min.y <= o.max.y && max.y >= o.min.y &&
			min.z <= o.max.z && max.z >= o.min.z) 
		{
			return true;
		}
		else 
		{
			return false;
		}
	}
};