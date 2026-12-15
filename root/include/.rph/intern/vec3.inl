#pragma once
#include "vec2.inl"

namespace rdn::intern
{
	template<typename T>
	class vec3
	{
	public:
		T x;
		T y;
		T z;

		explicit constexpr vec3(const T x, const vec2<T> yz)
		{
			this->x = x;
			this->y = yz.x;
			this->z = yz.y;
		}
		explicit constexpr vec3(const vec2<T> xy, const T z)
		{
			this->x = xy.x;
			this->y = xy.y;
			this->z = z;
		}
		explicit constexpr vec3(const T x, const T y, const T z)
		{
			this->x = x;
			this->y = y;
			this->z = z;
		}
		explicit constexpr vec3(const T v)
		{
			this->x = v;
			this->y = v;
			this->z = v;
		}

		constexpr vec3() = default;
		~vec3() = default;

		constexpr bool operator==(const vec3<T> rv) const
		{
			return (this->x == rv.x && this->y == rv.y && this->z == rv.z);
		}
		constexpr vec3<T> operator+(const vec3<T> rv) const
		{
			return vec3<T>(this->x + rv.x, this->y + rv.y, this->z + rv.z);
		}
		constexpr vec3<T> operator+=(const vec3<T> rv) const
		{
			return *this + rv;
		}
		constexpr vec3<T> operator-(const vec3<T> rv) const
		{
			return vec3<T>(this->x - rv.x, this->y - rv.y, this->z - rv.z);
		}
		constexpr vec3<T> operator-=(const vec3<T> rv) const
		{
			return *this - rv;
		}
		constexpr vec3<T> operator*(const vec3<T> rv) const
		{
			return vec3<T>(this->x * rv.x, this->y * rv.y, this->z * rv.z);
		}
		constexpr vec3<T> operator*=(const vec3<T> rv) const
		{
			return *this * rv;
		}
		constexpr vec3<T> operator/(const vec3<T> rv) const
		{
			return vec3<T>(this->x / rv.x, this->y / rv.y, this->z / rv.z);
		}
		constexpr vec3<T> operator/=(const vec3<T> rv) const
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
		explicit constexpr operator vec3<U>() const
		{
			return vec3<U>(static_cast<U>(this->x), static_cast<U>(this->y), static_cast<U>(this->z));
		}

		constexpr vec3<T> abs() const
		{
			return vec3<T>(::std::abs(this->x), ::std::abs(this->y), ::std::abs(this->z));
		}
		constexpr T length() const
		{
			return ::std::sqrt(::std::pow(this->x, static_cast<T>(2)) + ::std::pow(this->y, static_cast<T>(2)) + ::std::pow(this->z, static_cast<T>(2)));
		}
		constexpr vec3<T> normalize() const
		{
			return *this / vec3<T>(this->length());
		}

		static constexpr T dot(const vec3<T> a, const vec3<T> b)
		{
			const vec3<T> cache = a * b;
			return cache.x + cache.y + cache.z;
		}
		static constexpr T distance(const vec3<T> a, const vec3<T> b)
		{
			return intern::vec3<T>(a - b).abs().length();
		}
	};
}