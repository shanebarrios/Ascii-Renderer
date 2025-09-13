#pragma once

#pragma once

#include <type_traits>
#include <cmath>

template <typename T>
requires std::is_arithmetic_v<T>
class Vec2
{
public:
	T x, y;

	constexpr Vec2() : x{}, y{} {}

	explicit constexpr Vec2(T val) : x{ val }, y{ val } {}

	constexpr Vec2(T x, T y) : x{ x }, y{ y } {}

	template <typename U>
	explicit constexpr Vec2(const Vec2<U>& other) :
		x{ static_cast<T>(other.x) }, y{ static_cast<T>(other.y)} {
	}

	template <typename U>
	explicit constexpr operator Vec2<U>() const
	{
		return
		{
			static_cast<U>(x),
			static_cast<U>(y)
		};
	}

	constexpr T LengthSq() const
	{
		return x * x + y * y;
	}

	auto Length() const
	{
		return std::sqrt(x * x + y * y);
	}

	constexpr const T& operator[](size_t i) const
	{
		return i == 0 ? x : y;
	}

	constexpr T& operator[](size_t i)
	{
		return i == 0 ? x : y;
	}

	constexpr Vec2 operator-() const
	{
		return { -x, -y };
	}

	template <typename U>
	constexpr auto operator+(const Vec2<U>& other) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x + other.x, y + other.y };
	}

	template <typename U>
	constexpr Vec2& operator+=(const Vec2<U>& other)
	{
		x += other.x;
		y += other.y;
		return *this;
	}

	template <typename U>
	constexpr auto operator-(const Vec2<U>& other) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x - other.x, y - other.y };
	}

	template <typename U>
	constexpr Vec2& operator-=(const Vec2<U>& other)
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}

	template <typename U>
	constexpr auto operator*(const Vec2<U>& other) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x * other.x, y * other.y };
	}

	template <typename U>
	constexpr Vec2& operator*=(const Vec2<U>& other)
	{
		x *= other.x;
		y *= other.y;
		return *this;
	}

	template <typename U>
	constexpr auto operator*(U k) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x * k, y * k };
	}

	template <typename U>
	constexpr Vec2& operator*=(U k)
	{
		x *= k;
		y *= k;
		return *this;
	}

	template <typename U>
	constexpr auto operator/(const Vec2<U>& other) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x / other.x, y / other.y };
	}

	template <typename U>
	constexpr Vec2& operator/=(const Vec2<U>& other)
	{
		x /= other.x;
		y /= other.y;
		return *this;
	}

	template <typename U>
	constexpr auto operator/(U k) const -> Vec2<std::common_type_t<T, U>>
	{
		return { x / k, y / k };
	}

	template <typename U>
	constexpr Vec2& operator/=(U k)
	{
		x /= k;
		y /= k;
		return *this;
	}
};

using Vec2f = Vec2<float>;
using Vec2d = Vec2<double>;
using Vec2i = Vec2<int>;
using Vec2ui = Vec2<unsigned int>;

template <typename T, typename U>
constexpr auto operator*(U k, const Vec2<T>& v) -> Vec2<std::common_type_t<T, U>>
{
	return v * k;
}