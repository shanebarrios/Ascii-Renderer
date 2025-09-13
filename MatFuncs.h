#pragma once

#include "Mat.h"
#include "Transform.h"
#include <cmath>
#include <limits>

namespace detail
{
	template <typename T>
	struct DetTolerance
	{
		static constexpr T value{};
	};

	template <>
	struct DetTolerance<float>
	{
		static constexpr float value = 1e-6f;
	};

	template <>
	struct DetTolerance<double>
	{
		static constexpr double value = 1e-12;
	};
}

template <typename T>
constexpr T Determinant(const Mat<T, 2>& m)
{
	return m[0][0] * m[1][1] - m[0][1] * m[1][0];
}

template <typename T>
constexpr T Determinant(const Mat<T, 3>& m)
{
	return
		m[0][0] * m[1][1] * m[2][2] +
		m[0][1] * m[1][2] * m[2][0] +
		m[0][2] * m[1][0] * m[2][1] -
		m[0][2] * m[1][1] * m[2][0] -
		m[0][1] * m[1][0] * m[2][2] -
		m[0][0] * m[1][2] * m[2][1];
}

// ChatGPT my goat for this one
template <typename T>
constexpr T Determinant(const Mat<T, 4>& m)
{
	return
		m[0][0] * (m[1][1] * m[2][2] * m[3][3] + m[1][2] * m[2][3] * m[3][1] + m[1][3] * m[2][1] * m[3][2]
			- m[1][3] * m[2][2] * m[3][1] - m[1][2] * m[2][1] * m[3][3] - m[1][1] * m[2][3] * m[3][2]) -
		m[0][1] * (m[1][0] * m[2][2] * m[3][3] + m[1][2] * m[2][3] * m[3][0] + m[1][3] * m[2][0] * m[3][2]
			- m[1][3] * m[2][2] * m[3][0] - m[1][2] * m[2][0] * m[3][3] - m[1][0] * m[2][3] * m[3][2]) +
		m[0][2] * (m[1][0] * m[2][1] * m[3][3] + m[1][1] * m[2][3] * m[3][0] + m[1][3] * m[2][0] * m[3][1]
			- m[1][3] * m[2][1] * m[3][0] - m[1][1] * m[2][0] * m[3][3] - m[1][0] * m[2][3] * m[3][1]) -
		m[0][3] * (m[1][0] * m[2][1] * m[3][2] + m[1][1] * m[2][2] * m[3][0] + m[1][2] * m[2][0] * m[3][1]
			- m[1][2] * m[2][1] * m[3][0] - m[1][1] * m[2][0] * m[3][2] - m[1][0] * m[2][2] * m[3][1]);
}

template <typename T>
	requires std::is_floating_point_v<T>
inline Mat<T, 2> Inverse(const Mat<T, 2>& m)
{
	const T det = Determinant(m);
	if (std::abs(det) <= detail::DetTolerance<T>::value)
	{
		if constexpr (std::numeric_limits<T>::has_signaling_NaN)
			return Mat<T, 2>::Filled(std::numeric_limits<T>::signaling_NaN());
		else
			return Mat<T, 2>::Filled(std::numeric_limits<T>::quiet_NaN());
	}
	const T invDet = T(1) / det;
	return Mat<T, 2>{
		invDet* m[1][1], -invDet * m[0][1],
			-invDet * m[1][0], invDet* m[0][0]
	};
}

template <typename T>
	requires std::is_floating_point_v<T>
inline Mat<T, 3> Inverse(const Mat<T, 3>& m)
{
	const T det = Determinant(m);
	if (std::abs(det) <= detail::DetTolerance<T>::value)
	{
		if constexpr (std::numeric_limits<T>::has_signaling_NaN)
			return Mat<T, 3>::Filled(std::numeric_limits<T>::signaling_NaN());
		else
			return Mat<T, 3>::Filled(std::numeric_limits<T>::quiet_NaN());
	}
	const T invDet = T(1) / det;
	return Mat<T, 3>{
		invDet* (m[1][1] * m[2][2] - m[1][2] * m[2][1]),
			invDet* (m[0][2] * m[2][1] - m[0][1] * m[2][2]),
			invDet* (m[0][1] * m[1][2] - m[0][2] * m[1][1]),
			invDet* (m[1][2] * m[2][0] - m[1][0] * m[2][2]),
			invDet* (m[0][0] * m[2][2] - m[0][2] * m[2][0]),
			invDet* (m[0][2] * m[1][0] - m[0][0] * m[1][2]),
			invDet* (m[1][0] * m[2][1] - m[1][1] * m[2][0]),
			invDet* (m[0][1] * m[2][0] - m[0][0] * m[2][1]),
			invDet* (m[0][0] * m[1][1] - m[0][1] * m[1][0])
	};
}

template <typename T>
	requires std::is_floating_point_v<T>
inline Mat<T, 4> Inverse(const Mat<T, 4>& _m)
{
	Mat<T, 4> _inv;

	const T* m = &_m[0][0];
	T* inv = &_inv[0][0];

	inv[0] = m[5] * m[10] * m[15] -
		m[5] * m[11] * m[14] -
		m[9] * m[6] * m[15] +
		m[9] * m[7] * m[14] +
		m[13] * m[6] * m[11] -
		m[13] * m[7] * m[10];

	inv[4] = -m[4] * m[10] * m[15] +
		m[4] * m[11] * m[14] +
		m[8] * m[6] * m[15] -
		m[8] * m[7] * m[14] -
		m[12] * m[6] * m[11] +
		m[12] * m[7] * m[10];

	inv[8] = m[4] * m[9] * m[15] -
		m[4] * m[11] * m[13] -
		m[8] * m[5] * m[15] +
		m[8] * m[7] * m[13] +
		m[12] * m[5] * m[11] -
		m[12] * m[7] * m[9];

	inv[12] = -m[4] * m[9] * m[14] +
		m[4] * m[10] * m[13] +
		m[8] * m[5] * m[14] -
		m[8] * m[6] * m[13] -
		m[12] * m[5] * m[10] +
		m[12] * m[6] * m[9];

	inv[1] = -m[1] * m[10] * m[15] +
		m[1] * m[11] * m[14] +
		m[9] * m[2] * m[15] -
		m[9] * m[3] * m[14] -
		m[13] * m[2] * m[11] +
		m[13] * m[3] * m[10];

	inv[5] = m[0] * m[10] * m[15] -
		m[0] * m[11] * m[14] -
		m[8] * m[2] * m[15] +
		m[8] * m[3] * m[14] +
		m[12] * m[2] * m[11] -
		m[12] * m[3] * m[10];

	inv[9] = -m[0] * m[9] * m[15] +
		m[0] * m[11] * m[13] +
		m[8] * m[1] * m[15] -
		m[8] * m[3] * m[13] -
		m[12] * m[1] * m[11] +
		m[12] * m[3] * m[9];

	inv[13] = m[0] * m[9] * m[14] -
		m[0] * m[10] * m[13] -
		m[8] * m[1] * m[14] +
		m[8] * m[2] * m[13] +
		m[12] * m[1] * m[10] -
		m[12] * m[2] * m[9];

	inv[2] = m[1] * m[6] * m[15] -
		m[1] * m[7] * m[14] -
		m[5] * m[2] * m[15] +
		m[5] * m[3] * m[14] +
		m[13] * m[2] * m[7] -
		m[13] * m[3] * m[6];

	inv[6] = -m[0] * m[6] * m[15] +
		m[0] * m[7] * m[14] +
		m[4] * m[2] * m[15] -
		m[4] * m[3] * m[14] -
		m[12] * m[2] * m[7] +
		m[12] * m[3] * m[6];

	inv[10] = m[0] * m[5] * m[15] -
		m[0] * m[7] * m[13] -
		m[4] * m[1] * m[15] +
		m[4] * m[3] * m[13] +
		m[12] * m[1] * m[7] -
		m[12] * m[3] * m[5];

	inv[14] = -m[0] * m[5] * m[14] +
		m[0] * m[6] * m[13] +
		m[4] * m[1] * m[14] -
		m[4] * m[2] * m[13] -
		m[12] * m[1] * m[6] +
		m[12] * m[2] * m[5];

	inv[3] = -m[1] * m[6] * m[11] +
		m[1] * m[7] * m[10] +
		m[5] * m[2] * m[11] -
		m[5] * m[3] * m[10] -
		m[9] * m[2] * m[7] +
		m[9] * m[3] * m[6];

	inv[7] = m[0] * m[6] * m[11] -
		m[0] * m[7] * m[10] -
		m[4] * m[2] * m[11] +
		m[4] * m[3] * m[10] +
		m[8] * m[2] * m[7] -
		m[8] * m[3] * m[6];

	inv[11] = -m[0] * m[5] * m[11] +
		m[0] * m[7] * m[9] +
		m[4] * m[1] * m[11] -
		m[4] * m[3] * m[9] -
		m[8] * m[1] * m[7] +
		m[8] * m[3] * m[5];

	inv[15] = m[0] * m[5] * m[10] -
		m[0] * m[6] * m[9] -
		m[4] * m[1] * m[10] +
		m[4] * m[2] * m[9] +
		m[8] * m[1] * m[6] -
		m[8] * m[2] * m[5];

	const T det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];

	if (std::abs(det) <= detail::DetTolerance<T>::value)
	{
		if constexpr (std::numeric_limits<T>::has_signaling_NaN)
			return Mat<T, 4>::Filled(std::numeric_limits<T>::signaling_NaN());
		else
			return Mat<T, 4>::Filled(std::numeric_limits<T>::quiet_NaN());
	}

	const T invDet = T(1) / det;

	for (size_t i = 0; i < 16; i++)
		inv[i] *= invDet;

	return _inv;
}

template <typename T, size_t N>
constexpr Mat<T, N> Transpose(const Mat<T, N>& m)
{
	Mat<T, N> ret;
	for (size_t i = 0; i < N; i++)
	{
		for (size_t j = 0; j < N; j++)
		{
			ret[i][j] = m[j][i];
		}
	}
	return ret;
}

inline Transform Transpose(const Transform& t)
{
	return Transform{ Transpose(t.GetMat()), Transpose(t.GetInverseMat()) };
}

inline Transform Inverse(const Transform& t)
{
	return Transform{ t.GetInverseMat(), t.GetMat() };
}