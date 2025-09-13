#pragma once

#include "Mat.h"
#include "Vec3.h"

class Transform
{
public:
	static Transform Identity();

	static Transform Translate(float x, float y, float z);
	static Transform Translate(const Vec3f& v);

	static Transform Scale(const Vec3f& v);
	static Transform Scale(float x, float y, float z);
	static Transform Scale(float k);

	static Transform Rotate(const Vec3f& axis, float theta);

	static Transform LookAt(const Vec3f& eye, const Vec3f& center, const Vec3f& up);

	Transform(const Mat4f& mat);
	Transform(const Mat4f& mat, const Mat4f& inv);

	const Mat4f& GetMat() const { return m_Mat; }
	const Mat4f& GetInverseMat() const { return m_Inv; }

	Transform operator*(const Transform& other) const;

	Vec3f ApplyPoint(const Vec3f& p) const;
	Vec3f ApplyVector(const Vec3f& v) const;
	Vec3f ApplyNormal(const Vec3f& n) const;

private:
	Mat4f m_Mat;
	Mat4f m_Inv;
};