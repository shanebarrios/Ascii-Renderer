#pragma once

#include <cstring>
#include <type_traits>

template <typename T, size_t N>
requires std::is_arithmetic_v<T> && (N > 1)
class Mat
{
public:
	static constexpr size_t dim = N;

	static constexpr Mat Filled(T val)
	{
		Mat ret;
		for (size_t i = 0; i < N; i++)
			for (size_t j = 0; j < N; j++)
				ret.m_Data[i][j] = val;
		return ret;
	}

	static constexpr Mat Zero()
	{
		Mat ret;
		for (size_t i = 0; i < N; i++)
			for (size_t j = 0; j < N; j++)
				ret.m_Data[i][j] = T(0);
		return ret;
	}

	constexpr Mat() {};

	explicit constexpr Mat(T val)
	{
		for (size_t i = 0; i < N; i++)
			for (size_t j = 0; j < N; j++)
				m_Data[i][j] = i == j ? val : T(0);
	}

	Mat(const T(&arr)[N][N])
	{
		std::memcpy(m_Data, arr, sizeof(m_Data));
	}

	template <
		typename A, typename B,
		typename C, typename D,
		typename = std::enable_if_t<N == 2>>
		constexpr Mat(
			A a, B b,
			C c, D d)
	{
		m_Data[0][0] = T(a);
		m_Data[0][1] = T(b);
		m_Data[1][0] = T(c);
		m_Data[1][1] = T(d);
	}

	template <
		typename A, typename B, typename C,
		typename D, typename E, typename F,
		typename G, typename H, typename I,
		typename = std::enable_if_t<(N == 3)>>
		constexpr Mat(
			A a, B b, C c,
			D d, E e, F f,
			G g, H h, I i)
	{
		m_Data[0][0] = T(a);
		m_Data[0][1] = T(b);
		m_Data[0][2] = T(c);
		m_Data[1][0] = T(d);
		m_Data[1][1] = T(e);
		m_Data[1][2] = T(f);
		m_Data[2][0] = T(g);
		m_Data[2][1] = T(h);
		m_Data[2][2] = T(i);
	}

	template <
		typename A, typename B, typename C, typename D,
		typename E, typename F, typename G, typename H,
		typename I, typename J, typename K, typename L,
		typename M, typename N_, typename O, typename P,
		typename = std::enable_if_t<(N == 4)>>
		constexpr Mat(
			A a, B b, C c, D d,
			E e, F f, G g, H h,
			I i, J j, K k, L l,
			M m, N_ n, O o, P p)
	{
		m_Data[0][0] = T(a);
		m_Data[0][1] = T(b);
		m_Data[0][2] = T(c);
		m_Data[0][3] = T(d);
		m_Data[1][0] = T(e);
		m_Data[1][1] = T(f);
		m_Data[1][2] = T(g);
		m_Data[1][3] = T(h);
		m_Data[2][0] = T(i);
		m_Data[2][1] = T(j);
		m_Data[2][2] = T(k);
		m_Data[2][3] = T(l);
		m_Data[3][0] = T(m);
		m_Data[3][1] = T(n);
		m_Data[3][2] = T(o);
		m_Data[3][3] = T(p);
	}

	constexpr T(&operator[](size_t i))[N]
	{
		return m_Data[i];
	}

	constexpr const T(&operator[](size_t i) const)[N]
	{
		return m_Data[i];
	}

	constexpr Mat operator+(const Mat& other) const
	{
		Mat<T, N> result;
		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < N; j++)
			{
				result[i][j] = m_Data[i][j] + other[i][j];
			}
		}
		return result;
	}

	constexpr Mat& operator+=(const Mat& other)
	{
		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < N; j++)
			{
				m_Data[i][j] += other[i][j];
			}
		}
		return *this;
	}

	constexpr Mat operator-(const Mat& other) const
	{
		Mat<T, N> result;
		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < N; j++)
			{
				result[i][j] = m_Data[i][j] - other[i][j];
			}
		}
		return result;
	}

	constexpr Mat& operator-=(const Mat& other)
	{
		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < N; j++)
			{
				m_Data[i][j] -= other[i][j];
			}
		}
		return *this;
	}

	template <typename U>
	constexpr Mat operator*(U k) const
	{
		Mat<T, N> result;
		for (size_t i = 0; i < N; i++)
			for (size_t j = 0; j < N; j++)
				result[i][j] = m_Data[i][j] * k;
		return result;
	}

	template <typename U>
	constexpr Mat& operator*=(U k)
	{
		for (size_t i = 0; i < N; i++)
			for (size_t j = 0; j < N; j++)
				m_Data[i][j] *= k;
		return *this;
	}

	constexpr Mat operator*(const Mat& other) const
	{
		Mat m{};
		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < N; j++)
			{
				m[i][j] = {};
				for (size_t k = 0; k < N; k++)
				{
					m[i][j] += m_Data[i][k] * other[k][j];
				}
			}
		}
		return m;
	}

	constexpr Mat& operator*=(const Mat& other)
	{
		const Mat m = (*this) * other;
		*this = m;
		return *this;
	}

private:
	T m_Data[N][N];
};

using Mat2f = Mat<float, 2>;
using Mat2d = Mat<double, 2>;
using Mat2i = Mat<int, 2>;
using Mat2ui = Mat<unsigned int, 2>;

using Mat3f = Mat<float, 3>;
using Mat3d = Mat<double, 3>;
using Mat3i = Mat<int, 3>;
using Mat3ui = Mat<unsigned int, 3>;

using Mat4f = Mat<float, 4>;
using Mat4d = Mat<double, 4>;
using Mat4i = Mat<int, 4>;
using Mat4ui = Mat<unsigned int, 4>;

template <typename T, typename U, size_t N>
constexpr Mat<T, N> operator*(U k, const Mat<T, N>& mat)
{
	return mat * k;
}
