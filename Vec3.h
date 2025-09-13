#pragma once

#include <type_traits>
#include <cmath>

template <typename T>
requires std::is_arithmetic_v<T>
class Vec3
{
public:
	union { T x; T r; };
	union { T y; T g; };
	union { T z; T b; };

	constexpr Vec3() : x{}, y{}, z{} {}

	explicit constexpr Vec3(T val) : x{ val }, y{ val }, z{ val } {}

	constexpr Vec3(T _x, T _y, T _z) : x{ _x }, y{ _y }, z{ _z } {}

	template <typename U>
	explicit constexpr Vec3(const Vec3<U>& other) :
		x{ other.x }, y{ other.y }, z{ other.z } {
	}

	template <typename U>
	explicit constexpr operator Vec3<U>() const
	{
		return
		{
			static_cast<U>(x),
			static_cast<U>(y),
			static_cast<U>(z)
		};
	}

	constexpr T LengthSq() const
	{
		return x * x + y * y + z * z;
	}

	auto Length() const
	{
		return std::sqrt(x * x + y * y + z * z);
	}

	constexpr const T& operator[](size_t i) const
	{
		if (i == 0) return x;
		if (i == 1) return y;
		return z;
	}

	constexpr T& operator[](size_t i)
	{
		if (i == 0) return x;
		if (i == 1) return y;
		return z;
	}

	constexpr Vec3 operator-() const
	{
		return { -x, -y, -z };
	}

	template <typename U>
	constexpr auto operator+(const Vec3<U>& other) const->Vec3<std::common_type_t<T, U>>
	{
		return { x + other.x, y + other.y, z + other.z };
	}

	template <typename U>
	constexpr Vec3& operator+=(const Vec3<U>& other)
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	template <typename U>
	constexpr auto operator-(const Vec3<U>& other) const->Vec3<std::common_type_t<T, U>>
	{
		return { x - other.x, y - other.y, z - other.z };
	}

	template <typename U>
	constexpr Vec3& operator-=(const Vec3<U>& other)
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	template <typename U>
	constexpr auto operator*(const Vec3<U>& other) const->Vec3<std::common_type_t<T, U>>
	{
		return { x * other.x, y * other.y, z * other.z };
	}

	template <typename U>
	constexpr Vec3& operator*=(const Vec3<U>& other)
	{
		x *= other.x;
		y *= other.y;
		z *= other.z;
		return *this;
	}

	template <typename U>
	constexpr auto operator*(U k) const->Vec3<std::common_type_t<T, U>>
	{
		return { x * k, y * k, z * k };
	}

	template <typename U>
	constexpr Vec3& operator*=(U k)
	{
		x *= k;
		y *= k;
		z *= k;
		return *this;
	}

	template <typename U>
	constexpr auto operator/(const Vec3<U>& other) const->Vec3<std::common_type_t<T, U>>
	{
		return { x / other.x, y / other.y, z / other.z };
	}

	template <typename U>
	constexpr Vec3& operator/=(const Vec3<U>& other)
	{
		x /= other.x;
		y /= other.y;
		z /= other.z;
		return *this;
	}

	template <typename U>
	constexpr auto operator/(U k) const->Vec3<std::common_type_t<T, U>>
	{
		return { x / k, y / k, z / k };
	}

	template <typename U>
	constexpr Vec3& operator/=(U k)
	{
		x /= k;
		y /= k;
		z /= k;
		return *this;
	}
};

template <typename T, typename U>
constexpr auto operator*(U k, const Vec3<T>& v) -> Vec3<std::common_type_t<T, U>>
{
	return v * k;
}

using Vec3f = Vec3<float>;
using Vec3d = Vec3<double>;
using Vec3i = Vec3<int>;
using Vec3ui = Vec3<unsigned int>;

