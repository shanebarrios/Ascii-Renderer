#pragma once

#include "Vec2.h"
#include "Vec3.h"

struct CameraSpec
{
	Vec3f pos;
	Vec3f forward;

	float aspect;
	float vFov;
	float near;
	float far;
};

class Camera
{
public:
	explicit Camera(const CameraSpec& spec);

	Vec3f WorldToView(const Vec3f& v) const;

	Vec3f ViewToWorld(const Vec3f& v) const;

	Vec2f ViewToNDC(const Vec3f& v) const;

private:
	void UpdateBases();

private:
	Vec3f m_Position;
	Vec3f m_Right;
	Vec3f m_Up;
	Vec3f m_Forward;

	float m_VFov;
	float m_Aspect;
	float m_Near;
	float m_Far;

	float m_TanHalfFov;
};