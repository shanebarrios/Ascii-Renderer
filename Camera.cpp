#include "Camera.h"

#include <cmath>
#include "VecFuncs.h"

Camera::Camera(const CameraSpec& spec) :
	m_Position {spec.pos},
	m_Forward {spec.forward},
	m_VFov {spec.vFov},
	m_Aspect {spec.aspect},
	m_Near {spec.near},
	m_Far {spec.far},
	m_TanHalfFov {std::tanf(m_VFov / 2.0f)}
{
	UpdateBases();
}

void Camera::UpdateBases()
{
	constexpr Vec3f worldUp{ 0.0f, 1.0f, 0.0f };

	m_Forward = Normalize(m_Forward);
	m_Right = Normalize(Cross(m_Forward, worldUp));
	m_Up = Normalize(Cross(m_Right, m_Forward));
}

Vec3f Camera::ViewToWorld(const Vec3f& v) const
{
	return m_Position + 
		m_Right * v.x + 
		m_Up * v.y + 
		m_Forward * v.z;
}

Vec3f Camera::WorldToView(const Vec3f& v) const
{
	const Vec3f worldDir = v - m_Position;

	return
	{
		Dot(worldDir, m_Right),
		Dot(worldDir, m_Up),
		Dot(worldDir, m_Forward)
	};
}

Vec2f Camera::ViewToNDC(const Vec3f& v) const
{
	const float xc = v.x / (m_TanHalfFov * m_Aspect * v.z);
	const float yc = v.y / (m_TanHalfFov * v.z);

	return { xc, yc };
}