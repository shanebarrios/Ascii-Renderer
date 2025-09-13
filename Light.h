#pragma once

#include "Vec3.h"

class ILight
{
public:
	virtual ~ILight() = default;

	virtual float GetIntensity(const Vec3f& p, const Vec3f& n) const = 0;
};

class PointLight : public ILight
{
public:
	PointLight(const Vec3f& pos, float intensity) :
		m_Pos{ pos }, m_Intensity{ intensity } {}
	
	float GetIntensity(const Vec3f& p, const Vec3f& n) const override;
private:
	Vec3f m_Pos;
	float m_Intensity;
};