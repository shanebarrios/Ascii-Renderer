#pragma once

#include "Vec3.h"
#include "Vec2.h"
#include "VecFuncs.h"
#include <numbers>
#include <concepts>
#include <utility>
#include <tuple>

inline constexpr float PI = std::numbers::pi_v<float>;

template <typename T>
concept Parametrizable = requires(T t, Vec2f uv)
{
	{ T::ParamStepMax } -> std::convertible_to<Vec2i>;

	{ t.EvaluatePositionNormal(uv) } -> std::same_as<std::pair<Vec3f, Vec3f>>;
};

template <typename T>
class ParametricSurface
{
public:
	ParametricSurface()
	{
		static_assert(Parametrizable<T>);
	}

	class Iterator
	{
	public:
		using value_type = std::pair<Vec3f, Vec3f>;
		using pointer = const T*;

		Iterator(pointer surface, Vec2i stepIndex) : m_Surface{ surface }, m_StepIndex { stepIndex } {}

		value_type operator*() const 
		{ 
			const Vec2f uv = static_cast<Vec2f>(m_StepIndex) / static_cast<Vec2f>(T::ParamStepMax); 
			return m_Surface->EvaluatePositionNormal(uv);
		}

		Iterator& operator++() 
		{
			m_StepIndex.y++;
			if (m_StepIndex.y >= T::ParamStepMax.y)
			{
				m_StepIndex.y = 0;
				m_StepIndex.x++;
			}
			return *this;
		}

		bool operator== (const Iterator& other) const 
		{ 
			return 
				m_StepIndex.x == other.m_StepIndex.x &&
				m_StepIndex.y == other.m_StepIndex.y; 
		}
		bool operator!= (const Iterator& other) const 
		{
			return !(*this == other);
		}
		
	private:
		pointer m_Surface;
		Vec2i m_StepIndex;
	};

	Iterator begin() const { return Iterator{ static_cast<const T*>(this), Vec2i{0, 0} }; }
	Iterator end() const { return Iterator{ static_cast<const T*>(this), Vec2i{T::ParamStepMax.x, 0} }; }
};

class Donut : public ParametricSurface<Donut>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	Donut(float r1, float r2) :
		m_R1{ r1 }, m_R2{ r2 } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float theta = uv.x * 2.0f * PI;
		const float phi = uv.y * 2.0f * PI;

		const float cosTheta = std::cosf(theta);
		const float sinTheta = std::sinf(theta);
		const float cosPhi = std::cosf(phi);
		const float sinPhi = std::sinf(phi);

		const Vec3f p
		{
			cosPhi * (m_R2 + m_R1 * cosTheta),
			m_R1 * sinTheta,
			-sinPhi * (m_R2 + m_R1 * cosTheta)
		};

		const Vec3f n
		{
			cosPhi * cosTheta,
			sinTheta,
			-sinPhi * cosTheta
		};

		return { p, n };
	}

private:
	float m_R1;
	float m_R2;
};

class Sphere : public ParametricSurface<Sphere>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	explicit Sphere(float radius) : m_Radius{ radius } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float theta = uv.x * 2.0f * PI;
		const float phi = uv.y * 2.0f * PI;

		const float cosTheta = std::cosf(theta);
		const float sinTheta = std::sinf(theta);
		const float cosPhi = std::cosf(phi);
		const float sinPhi = std::sinf(phi);

		const Vec3f p
		{
			m_Radius * cosTheta * sinPhi,
			m_Radius * sinTheta * sinPhi,
			m_Radius * cosPhi
		};

		const Vec3f n = Normalize(p);

		return { p, n };
	}

private:
	float m_Radius;
}; 

class Disk : public ParametricSurface<Disk>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	explicit Disk(float radius, bool negateNormal = false) : m_Radius{ radius }, m_NegateNormal{ negateNormal } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float theta = uv.x * 2.0f * PI;
		const float r = uv.y * m_Radius;

		const float cosTheta = std::cosf(theta);
		const float sinTheta = std::sinf(theta);

		const Vec3f p
		{
			r * cosTheta,
			r * sinTheta,
			0.0f
		};

		const Vec3f n
		{
			0.0f,
			0.0f,
			m_NegateNormal ? -1.0f : 1.0f
		};

		return { p, n };
	}

private:
 	float m_Radius;
	bool m_NegateNormal;
};

class OpenCylinder : public ParametricSurface<OpenCylinder>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	OpenCylinder(float radius, float height) :
		m_Radius{ radius }, m_Height{ height } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float theta = uv.x * 2.0f * PI;
		const float h = m_Height * (uv.y - 0.5f);

		const float cosTheta = std::cosf(theta);
		const float sinTheta = std::sinf(theta);

		const Vec3f p
		{
			m_Radius * cosTheta,
			m_Radius * sinTheta,
			h
		};

		const Vec3f n
		{
			p.x,
			p.y,
			0.0f
		};

		return { p, n };
	}

private:
	float m_Radius;
	float m_Height;
};

class OpenCone : public ParametricSurface<OpenCone>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	OpenCone(float height, float radius) :
		m_Height{ height }, m_Radius{ radius } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float theta = uv.x * 2.0f * PI;
		const float r = m_Radius * uv.y;
		const float z = uv.y * m_Height;

		const float cosTheta = std::cosf(theta);
		const float sinTheta = std::sinf(theta);

		const Vec3f p
		{
			r * cosTheta,
			r * sinTheta,
			z
		};

		const Vec3f n
		{
			m_Height * cosTheta,
			m_Height * sinTheta,
			-m_Radius
		};

		return { p, n };
	}

private:
	float m_Height;
	float m_Radius;
};

class Rectangle : public ParametricSurface<Rectangle>
{
public:
	static constexpr Vec2i ParamStepMax{ 100, 100 };

	Rectangle(float width, float height, bool negateNormal = false) :
		m_Width{ width }, m_Height{ height }, m_NegateNormal{ negateNormal } {}

	std::pair<Vec3f, Vec3f> EvaluatePositionNormal(Vec2f uv) const
	{
		const float x = m_Width * (uv.x - 0.5f);
		const float y = m_Height * (uv.y - 0.5f);

		const Vec3f p{ x, y, 0.0f };

		const Vec3f n{ 0.0f, 0.0f, m_NegateNormal ? -1.0f : 1.0f };

		return { p, n };
	}
private:
	float m_Width;
	float m_Height;
	bool m_NegateNormal;
};