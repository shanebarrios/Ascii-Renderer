#pragma once

#include "Vec3.h"
#include "Vec2.h"
#include <cmath>

template <typename T>
inline Vec2<T> Normalize(const Vec2<T>& v1)
{
	const auto l = v1.Length();
	return
	{
		v1.x / l,
		v1.y / l
	};
}

template <typename T>
inline Vec3<T> Normalize(const Vec3<T>& v1)
{
	const auto l = v1.Length();
	return
	{
		v1.x / l,
		v1.y / l,
		v1.z / l
	};
}

template <typename T>
constexpr T Dot(const Vec2<T>& v1, const Vec2<T>& v2)
{
	return v1.x * v2.x + v1.y * v2.y;
}

template <typename T>
constexpr T Dot(const Vec3<T>& v1, const Vec3<T>& v2)
{
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

template <typename T, typename F>
constexpr Vec2<T> Lerp(const Vec2<T>& v1, const Vec2<T>& v2, F alpha)
{
	const auto q = static_cast<F>(1) - alpha;
	return
	{
		v1.x * q + v2.x * alpha,
		v1.y * q + v2.y * alpha
	};
}

template <typename T, typename F>
constexpr Vec3<T> Lerp(const Vec3<T>& v1, const Vec3<T>& v2, F alpha)
{
	const auto q = static_cast<F>(1) - alpha;
	return
	{
		v1.x * q + v2.x * alpha,
		v1.y * q + v2.y * alpha,
		v1.z * q + v2.z * alpha
	};
}

template <typename T>
constexpr Vec2<T> Min(const Vec2<T>& v1, const Vec2<T>& v2)
{
	return
	{
		std::min(v1.x, v2.x),
		std::min(v1.y, v2.y)
	};
}

template <typename T>
constexpr Vec3<T> Min(const Vec3<T>& v1, const Vec3<T>& v2)
{
	return
	{
		std::min(v1.x, v2.x),
		std::min(v1.y, v2.y),
		std::min(v1.z, v2.z)
	};
}

template <typename T>
constexpr Vec2<T> Max(const Vec2<T>& v1, const Vec2<T>& v2)
{
	return
	{
		std::max(v1.x, v2.x),
		std::max(v1.y, v2.y)
	};
}

template <typename T>
constexpr Vec3<T> Max(const Vec3<T>& v1, const Vec3<T>& v2)
{
	return
	{
		std::max(v1.x, v2.x),
		std::max(v1.y, v2.y),
		std::max(v1.z, v2.z)
	};
}

template <typename T>
constexpr Vec3<T> Cross(const Vec3<T>& v1, const Vec3<T>& v2)
{
	return
	{
		v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x
	};
}

template <typename T>
constexpr Vec3<T> GramSchmidt(const Vec3<T>& v1, const Vec3<T>& v2)
{
	return v1 - Dot(v1, v2) * v2;
}