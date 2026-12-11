// state machine of TRex, switches state by distance to player and selects animation
#pragma once
#include "Animation.h"
#include "GEMMath.h"
#include "Camera.h"
#include <cmath>
#include <numbers>
#include <string>

//Here's the implementation of Animation Controller with a simple state machine
//In more practical projects, I think AC should be a module(class) rather than this simple one.

class TRexController
{
public:
	enum class TRexState
	{
		Idle,
		Roar,
		Chase,
		Attack,
		Dead
	};
	TRexState state = TRexState::Idle;
	AnimationInstance anim;
	Vec3 position;
	float stateTime{};
	float yaw{};
	float speed = 4.0f;
	bool hitDone = false;
	int hp = 3;

	void changeState(TRexState newState) 
	{
		anim.resetAnimationTime();
		state = newState;
		stateTime = 0.0f;
		hitDone = false;
	}


	Matrix4 getWorld() const
	{
		Matrix4 S = Matrix4::scaling(Vec3(0.01f, 0.01f, 0.01f));
		Matrix4 R = Matrix4::rotateY(yaw + std::numbers::pi_v<float>);//right towards direction
		Matrix4 T = Matrix4::translation(position);
		return T * R * S; //scale first, then rotate, then trans
	}

	float duration(const std::string& name) const
	{
		return anim.animation->animations[name].duration();
	}

	void takeHit(Vec3 playerPos) 
	{
		if (state == TRexState::Dead) 
		{
			return;
		}
		Vec3 dir = playerPos - position;
		dir.y = 0;
		float d = dir.length();
		if (d < 6) 
		{
			hp--;
		}
		if (hp == 0) 
		{
			changeState(TRexState::Dead);
		}
	}

	void update(float dt, Camera& player) 
	{
		stateTime += dt;
		Vec3 dir = player.position - position;
		dir.y = 0;
		float d = dir.length();
		dir = dir.normalize();

		switch (state) 
		{
		case TRexState::Idle:
			if (d < 20)
			{
				changeState(TRexState::Roar);
			}
			break;
		case TRexState::Roar:
			if (stateTime >= duration("roar"))
			{
				changeState(TRexState::Chase);
			}
			break;
		case TRexState::Chase:
			if (d < 4)
			{
				changeState(TRexState::Attack);
			}
			else if (d > 30)
			{
				changeState(TRexState::Idle);
			}
			break;
		case TRexState::Attack:
			if (stateTime >= duration("attack") && d < 4)
			{
				changeState(TRexState::Attack);
			}
			else if (stateTime >= duration("attack") && d >= 4)
			{
				changeState(TRexState::Chase);
			}
			break;
		case TRexState::Dead:
			break;
		}

		switch (state)
		{
		case TRexState::Idle:
			anim.update("Idle", dt);
			break;
		case TRexState::Roar:
			yaw = atan2(dir.x, dir.z);
			anim.update("roar", dt);
			break;
		case TRexState::Chase:
			position += dir * (speed * dt);
			yaw = atan2(dir.x, dir.z);
			anim.update("Run", dt);
			break;
		case TRexState::Attack:
			yaw = atan2(dir.x, dir.z);
			anim.update("attack", dt);
			if (!hitDone && stateTime > duration("attack") * 0.5f && d < 4) 
			{
				player.hp -= 20;
				player.position += dir * 3.0f;
				hitDone = true;
			}
			break;
		case TRexState::Dead:
			if (stateTime < duration("death")) 
			{
				anim.update("death", dt);
			}
			break;
		}
	}
};

