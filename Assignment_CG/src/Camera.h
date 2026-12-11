//First-person camera, mouse controls the yaw/pitch, WASD controls movement on the ground plane
//a really simple implementation of Player: bind HP to Camera
//If time is enough the Gameplay part should be seperated classes, but this is a CG assignment
#pragma once
#include "GEMMath.h"
#include "Window.h"
#include <algorithm>
#include <numbers>

class Camera
{
public:
	Vec3 position = Vec3(0.0f, 2.0f, -10.0f);
	Vec3 forward = Vec3(0.0f, 0.0f, 1.0f);
	float yaw = 0.0f;
	float pitch = 0.0f;
	float moveSpeed = 5.0f;
	float mouseSensitivity = 0.003f;
	int hp = 100;

	void update(const Window& w, float dt)
	{
		//mouse movement to y/p rotation(Version 2,limit the boundary)
		POINT center(w.width / 2, w.height / 2);
		ClientToScreen(w.hwnd, &center);
		POINT cursor{};
		GetCursorPos(&cursor);
		float dx = static_cast<float>(cursor.x) - static_cast<float>(center.x);
		float dy = static_cast<float>(cursor.y) - static_cast<float>(center.y);
		yaw += dx * mouseSensitivity;
		pitch -= dy * mouseSensitivity;
		pitch = std::clamp(pitch, std::numbers::pi_v<float> *-89.0f/180.0f, std::numbers::pi_v<float> *89.0f/180.0f);
		SetCursorPos(center.x, center.y);
		
		//y/p to forward vector
		forward.x = cosf(pitch) * sinf(yaw);
		forward.y = sinf(pitch);
		forward.z = cosf(pitch) * cosf(yaw);

		//movement direction
		Vec3 temp = forward;
		temp.y = 0.0f;
		Vec3 walkForward = temp.normalize();
		Vec3 right = Vec3(0.0f, 1.0f, 0.0f).Cross(walkForward).normalize();

		//WASD
		float step = moveSpeed * dt;

		if (w.keys['W'])
		{
			position += walkForward * step;
		}

		if(w.keys['S'])
		{
			position -= walkForward * step;
		}

		if(w.keys['A'])
		{
			position -= right * step;
		}

		if (w.keys['D']) 
		{
			position += right * step;
		}
	}

	Matrix4 getView() const
	{
		return Matrix4::lookAt(position, position + forward, Vec3(0, 1, 0));
	}
};