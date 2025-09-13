#include "Light.h"

#include <cmath>
#include "VecFuncs.h"

float PointLight::GetIntensity(const Vec3f& p, const Vec3f& n) const
{
	const Vec3f pointToLight = m_Pos - p;
	const float cosTheta = std::max(Dot(Normalize(pointToLight), n), 0.0f);

	const float distSq = pointToLight.LengthSq();

	return std::min(cosTheta * m_Intensity, 1.0f);
}