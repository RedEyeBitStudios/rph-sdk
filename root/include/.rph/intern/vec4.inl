#pragma once
#include "vec2.inl"
#include "vec3.inl"

namespace rdn::intern
{
	template<typename T>
	class vec4
	{
	public:
		T x;
		T y;
		T z;
		T w;

		explicit constexpr vec4(const vec3<T> xyz, const T w)
		{
			this->x = xyz.x;
			this->y = xyz.y;
			this->z = xyz.z;
			this->w = w;
		}
		explicit constexpr vec4(const T x, const vec3<T> yzw)
		{
			this->x = x;
			this->y = yzw.x;
			this->z = yzw.y;
			this->w = yzw.z;
		}

		explicit constexpr vec4(const vec2<T> xy, const T z, const T w)
		{
			this->x = xy.x;
			this->y = xy.y;
			this->z = z;
			this->w = w;
		}
		explicit constexpr vec4(const T x, const vec2<T> yz, const T w)
		{
			this->x = x;
			this->y = yz.x;
			this->z = yz.y;
			this->w = w;
		}
		explicit constexpr vec4(const T x, const T y, const vec2<T> zw)
		{
			this->x = x;
			this->y = y;
			this->z = zw.x;
			this->w = zw.y;
		}
		
		explicit constexpr vec4(const T x, const T y, const T z, const T w)
		{
			this->x = x;
			this->y = y;
			this->z = z;
			this->w = w;
		}
		explicit constexpr vec4(const T v)
		{
			this->x = v;
			this->y = v;
			this->z = v;
			this->w = v;
		}

		constexpr vec4() = default;
		~vec4() = default;

		constexpr bool operator==(const vec4<T> rv) const
		{
			return (this->x == rv.x && this->y == rv.y && this->z == rv.z && this->w == rv.w);
		}
		constexpr vec4<T> operator+(const vec4<T> rv) const
		{
			return vec4<T>(this->x + rv.x, this->y + rv.y, this->z + rv.z, this->w + rv.w);
		}
		constexpr vec4<T> operator+=(const vec4<T> rv) const
		{
			return *this + rv;
		}
		constexpr vec4<T> operator-(const vec4<T> rv) const
		{
			return vec4<T>(this->x - rv.x, this->y - rv.y, this->z - rv.z, this->w - rv.w);
		}
		constexpr vec4<T> operator-=(const vec4<T> rv) const
		{
			return *this - rv;
		}
		constexpr vec4<T> operator*(const vec4<T> rv) const
		{
			return vec4<T>(this->x * rv.x, this->y * rv.y, this->z * rv.z, this->w * rv.w);
		}
		constexpr vec4<T> operator*=(const vec4<T> rv) const
		{
			return *this * rv;
		}
		constexpr vec4<T> operator/(const vec4<T> rv) const
		{
			return vec4<T>(this->x / rv.x, this->y / rv.y, this->z / rv.z, this->w / rv.w);
		}
		constexpr vec4<T> operator/=(const vec4<T> rv) const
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
		explicit constexpr operator vec4<U>() const
		{
			return vec4<U>(static_cast<U>(this->x), static_cast<U>(this->y), static_cast<U>(this->z), static_cast<U>(this->w));
		}

		constexpr vec4<T> abs() const
		{
			return vec4<T>(::std::abs(this->x), ::std::abs(this->y), ::std::abs(this->z), ::std::abs(this->w));
		}
		constexpr T length() const
		{
			return ::std::sqrt(::std::pow(this->x, static_cast<T>(2)) + ::std::pow(this->y, static_cast<T>(2)) + ::std::pow(this->z, static_cast<T>(2)) + ::std::pow(this->w, static_cast<T>(2)));
		}
		constexpr vec4<T> normalize() const
		{
			return *this / vec4<T>(this->length());
		}

		static constexpr T dot(const vec4<T> a, const vec4<T> b)
		{
			const intern::vec4<T> cache = a * b;
			return cache.x + cache.y + cache.z + cache.w;
		}
		static constexpr T distance(const vec4<T> a, const vec4<T> b)
		{
			return intern::vec4<T>(a - b).abs().length();
		}
	};
}