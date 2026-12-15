#pragma once

#include <cmath>

namespace rdn::intern
{
	template<typename T>
	class vec2
	{
	public:
		T x;
		T y;

		explicit constexpr vec2(const T x, const T y)
		{
			this->x = x;
			this->y = y;
		}
		explicit constexpr vec2(const T v)
		{
			this->x = v;
			this->y = v;
		}

		constexpr vec2() = default;
		~vec2() = default;

		constexpr bool operator==(const vec2<T> rv) const
		{
			return (this->x == rv.x && this->y == rv.y);
		}
		constexpr vec2<T> operator+(const vec2<T> rv) const
		{
			return vec2<T>(this->x + rv.x, this->y + rv.y);
		}
		constexpr vec2<T> operator+=(const vec2<T> rv) const
		{
			return *this + rv;
		}
		constexpr vec2<T> operator-(const vec2<T> rv) const
		{
			return vec2<T>(this->x - rv.x, this->y - rv.y);
		}
		constexpr vec2<T> operator-=(const vec2<T> rv) const
		{
			return *this - rv;
		}
		constexpr vec2<T> operator*(const vec2<T> rv) const
		{
			return vec2<T>(this->x * rv.x, this->y * rv.y);
		}
		constexpr vec2<T> operator*=(const vec2<T> rv) const
		{
			return *this * rv;
		}
		constexpr vec2<T> operator/(const vec2<T> rv) const
		{
			return vec2<T>(this->x / rv.x, this->y / rv.y);
		}
		constexpr vec2<T> operator/=(const vec2<T> rv) const
		{
			return *this / rv;
		}
		constexpr T operator[](const size_t index) const
		{
			return reinterpret_cast<const T*>(this)[index];
		}
		constexpr T& operator[](const size_t index)
		{
			return reinterpret_cast<T*>(this)[index];
		}

		template<typename U>
		explicit constexpr operator vec2<U>() const
		{
			return vec2<U>(static_cast<U>(this->x), static_cast<U>(this->y));
		}

		constexpr vec2<T> abs() const
		{
			return vec2<T>( ::std::abs(this->x), ::std::abs(this->y));
		}
		constexpr T length() const
		{
			return  ::std::sqrt(::std::pow(this->x, static_cast<T>(2)) + ::std::pow(this->y, static_cast<T>(2)));
		}
		constexpr vec2<T> normalize() const
		{
			return *this / vec2<T>(this->length());
		}

		static constexpr T dot(const vec2<T> a, const vec2<T> b)
		{
			const intern::vec2<T> cache = a * b;
			return cache.x + cache.y;
		}
		static constexpr T distance(const vec2<T> a, const vec2<T> b)
		{
			return vec2<T>(a - b).abs().length();
		}
	};
}

