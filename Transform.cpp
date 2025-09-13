#include "Transform.h"

#include "VecFuncs.h"
#include "MatFuncs.h"
#include <cmath>

Transform Transform::Identity()
{
	return Transform{ Mat4f{1.0}, Mat4f{1.0} };
}

Transform Transform::Translate(float x, float y, float z)
{
	const Mat4f m
	{
		1, 0, 0, x,
		0, 1, 0, y,
		0, 0, 1, z,
		0, 0, 0, 1
	};
	const Mat4f invM
	{
		1, 0, 0, -x,
		0, 1, 0, -y,
		0, 0, 1, -z,
		0, 0, 0, 1
	};
	return Transform{ m, invM };
}

Transform Transform::Translate(const Vec3f& v)
{
	return Transform::Translate(v.x, v.y, v.z);
}

Transform Transform::Scale(float x, float y, float z)
{
	const Mat4f m
	{
		x, 0, 0, 0,
		0, y, 0, 0,
		0, 0, z, 0,
		0, 0, 0, 1
	};
	const Mat4f invM
	{
		1 / x, 0, 0, 0,
		0, 1 / y, 0, 0,
		0, 0, 1 / z, 0,
		0, 0, 0, 1
	};
	return Transform{ m, invM };
}

Transform Transform::Scale(float k)
{
	return Transform::Scale(k, k, k);
}

Transform Transform::Scale(const Vec3f& v)
{
	return Transform::Scale(v.x, v.y, v.z);
}

Transform Transform::Rotate(const Vec3f& axis, float theta)
{
	const Vec3f v = Normalize(axis);

	const float x = v.x;
	const float y = v.y;
	const float z = v.z;

	const float c = std::cos(theta);
	const float s = std::sin(theta);
	const float t = 1 - c;

	const Mat4f m
	{
		t * x * x + c, t * x * y - s * z, t * x * z + s * y, 0,
		t * x * y + s * z, t * y * y + c, t * y * z - s * x, 0,
		t * x * z - s * y, t * y * z + s * x, t * z * z + c, 0,
		0, 0, 0, 1
	};
	const Mat4f invM = Transpose(m);
	return Transform{ m, invM };
}

Transform Transform::LookAt(const Vec3f& eye, const Vec3f& center, const Vec3f& worldUp)
{
	const Vec3f dir = Normalize(eye - center);
	const Vec3f right = Normalize(Cross(worldUp, dir));
	const Vec3f up = Cross(dir, right);
	const Mat4f invM
	{
		right.x, up.x, dir.x, eye.x,
		right.y, up.y, dir.y, eye.y,
		right.z, up.z, dir.z, eye.z,
		0, 0, 0, 1
	};
	const Mat4f m = Inverse(invM);
	return Transform{ m, invM };
}

Transform::Transform(const Mat4f& m) :
	m_Mat{ m },
	m_Inv{ Inverse(m) }
{

}

Transform::Transform(const Mat4f& m, const Mat4f& inv) :
	m_Mat{ m },
	m_Inv{ inv }
{
}

Vec3f Transform::ApplyPoint(const Vec3f& p) const
{
	const Mat4f& m = m_Mat;
	const float x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
	const float y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
	const float z = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
	const float w = m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3];

	return Vec3f{ x / w, y / w, z / w };
}

Vec3f Transform::ApplyVector(const Vec3f& d) const
{
	const Mat4f& m = m_Mat;
	const float x = m[0][0] * d.x + m[0][1] * d.y + m[0][2] * d.z;
	const float y = m[1][0] * d.x + m[1][1] * d.y + m[1][2] * d.z;
	const float z = m[2][0] * d.x + m[2][1] * d.y + m[2][2] * d.z;

	return Vec3f{ x, y, z };
}

Vec3f Transform::ApplyNormal(const Vec3f& n) const
{
	const Mat4f& m = m_Inv;
	const float x = m[0][0] * n.x + m[1][0] * n.y + m[2][0] * n.z;
	const float y = m[0][1] * n.x + m[1][1] * n.y + m[2][1] * n.z;
	const float z = m[0][2] * n.x + m[1][2] * n.y + m[2][2] * n.z;

	return Vec3f{ x, y, z };
}

Transform Transform::operator*(const Transform& other) const
{
	return Transform{ m_Mat * other.m_Mat, other.m_Inv * m_Inv };
}
