// Math tools 
#pragma once

#define _USE_MATH_DEFINES
#include <cmath>
#include <algorithm>
#include <cassert>

#define SQ(x) ((x) * (x))

template <typename T>
static T lerp(const T a, const T b, float t)
{
	return a * (1.0f - t) + (b * t);
}

// Vector 3D
class Vec3
{
public:
	union
	{
		float v[3];
		struct { float x, y, z; };
	};

	Vec3() : 
		x{ 0.0f }, y{ 0.0f }, z{ 0.0f }
	{}

	Vec3(float ix, float iy, float iz) : 
		x{ ix }, y{ iy }, z{ iz }
	{}

	//basic operators
	Vec3 operator +(const Vec3& pVec) const
	{
		return Vec3(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2]);
	}

	Vec3& operator +=(const Vec3& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		return *this;
	}

	Vec3& operator+=(const float val)
	{
		v[0] += val;
		v[1] += val;
		v[2] += val;
		return *this;
	}

	Vec3 operator *(const Vec3& pVec) const
	{
		return Vec3(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2]);
	}

	Vec3 operator *(const float val) const
	{
		return Vec3(v[0] * val, v[1] * val, v[2] * val);
	}

	Vec3& operator *=(const Vec3& pVec)
	{
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		return *this;
	}

	Vec3& operator *=(const float val)
	{
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		return *this;
	}

	Vec3 operator - () const
	{
		return Vec3(-v[0], -v[1], -v[2]);
	}

	Vec3 operator -(const Vec3& pVec) const
	{
		return Vec3(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2]);
	}

	Vec3& operator-=(const Vec3& pVec)
	{
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		return *this;
	}

	Vec3& operator-=(const float val)
	{
		v[0] -= val;
		v[1] -= val;
		v[2] -= val;
		return *this;
	}

	Vec3 operator /(const float val) const
	{
		return Vec3(v[0] / val, v[1] / val, v[2] / val);
	}

	Vec3 operator /(const Vec3& pVec) const
	{
		return Vec3(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2]);
	}

	Vec3& operator/=(const Vec3& pVec)
	{
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		return *this;
	}

	Vec3& operator/=(const float val)
	{
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		return *this;
	}

	//length/normalize
	float length() const
	{
		return sqrtf(SQ(v[0]) + SQ(v[1]) + SQ(v[2]));
	}

	float lengthSq() const
	{
		return SQ(v[0]) + SQ(v[1]) + SQ(v[2]);
	}

	Vec3 normalize() const
	{
		float len = 1.0f / length();
		return Vec3(x * len, y * len, z * len);
	}

	float normalize_GetLength()
	{
		float length = this->length();
		float len = 1.0f / length;
		v[0] *= len; v[1] *= len; v[2] *= len;
		return length;
	}

	//dot/cross product
	float Dot(const Vec3& pVec) const
	{
		return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2];
	}

	Vec3 Cross(const Vec3& v1) const
	{
		return Vec3(y * v1.z - z * v1.y,
			z * v1.x - x * v1.z,
			x * v1.y - y * v1.x);
	}

	//Min/Max
	static Vec3 Max(const Vec3& v1, const Vec3& v2)
	{
		return Vec3(std::max(v1.v[0], v2.v[0]),
			std::max(v1.v[1], v2.v[1]),
			std::max(v1.v[2], v2.v[2]));
	}

	static Vec3 Min(const Vec3& v1, const Vec3& v2)
	{
		return Vec3(std::min(v1.v[0], v2.v[0]),
			std::min(v1.v[1], v2.v[1]),
			std::min(v1.v[2], v2.v[2]));
	}

	float Max() const
	{
		return std::max(x, std::max(y, z));
	}

	float Min() const
	{
		return std::min(x, std::min(y, z));
	}
};

// Vector 4D
class Vec4
{
public:
	union
	{
		float v[4];
		struct { float x, y, z, w; };
	};

	Vec4() :
		x{ 0.0f }, y{ 0.0f }, z{ 0.0f }, w{ 0.0f }
	{
	}

	Vec4(float ix, float iy, float iz, float iw) :
		x{ ix }, y{ iy }, z{ iz }, w{ iw }
	{
	}

	Vec4(Vec3 v, float iw) :
		x{ v.x }, y{ v.y }, z{ v.z }, w{ iw } 
	{
	}

	//basic operators
	Vec4 operator +(const Vec4& pVec) const
	{
		return Vec4(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2], v[3] + pVec.v[3]);
	}

	Vec4& operator +=(const Vec4& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		v[3] += pVec.v[3];
		return *this;
	}

	Vec4& operator +=(const float val)
	{
		v[0] += val;
		v[1] += val;
		v[2] += val;
		v[3] += val;
		return *this;
	}

	Vec4 operator *(const Vec4& pVec) const
	{
		return Vec4(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2], v[3] * pVec.v[3]);
	}

	Vec4 operator *(const float val) const
	{
		return Vec4(v[0] * val, v[1] * val, v[2] * val, v[3] * val);
	}

	Vec4& operator *=(const Vec4& pVec)
	{
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		v[3] *= pVec.v[3];
		return *this;
	}

	Vec4& operator *=(const float val)
	{
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		v[3] *= val;
		return *this;
	}

	Vec4 operator - () const
	{
		return Vec4(-v[0], -v[1], -v[2], -v[3]);
	}

	Vec4 operator -(const Vec4& pVec) const
	{
		return Vec4(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2], v[3] - pVec.v[3]);
	}

	Vec4& operator-=(const Vec4& pVec)
	{
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		v[3] -= pVec.v[3];
		return *this;
	}

	Vec4& operator-=(const float val)
	{
		v[0] -= val;
		v[1] -= val;
		v[2] -= val;
		v[3] -= val;
		return *this;
	}

	Vec4 operator /(const float val) const
	{
		return Vec4(v[0] / val, v[1] / val, v[2] / val, v[3] / val);
	}

	Vec4 operator /(const Vec4& pVec) const
	{
		return Vec4(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2], v[3] / pVec.v[3]);
	}

	Vec4& operator/=(const Vec4& pVec)
	{
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		v[3] /= pVec.v[3];
		return *this;
	}

	Vec4& operator/=(const float val)
	{
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		v[3] /= val;
		return *this;
	}

	//length/normalize
	float length() const
	{
		return sqrtf(SQ(v[0]) + SQ(v[1]) + SQ(v[2]) + SQ(v[3]));
	}

	float lengthSq() const
	{
		return SQ(v[0]) + SQ(v[1]) + SQ(v[2]) + SQ(v[3]);
	}

	//dot/cross product
	float Dot(const Vec4& pVec) const
	{
		return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2] + v[3] * pVec.v[3];
	}

	//Min/Max
	static Vec4 Max(const Vec4& v1, const Vec4& v2)
	{
		return Vec4(std::max(v1.v[0], v2.v[0]),
			std::max(v1.v[1], v2.v[1]),
			std::max(v1.v[2], v2.v[2]),
			std::max(v1.v[3], v2.v[3]));
	}

	static Vec4 Min(const Vec4& v1, const Vec4& v2)
	{
		return Vec4(std::min(v1.v[0], v2.v[0]),
			std::min(v1.v[1], v2.v[1]),
			std::min(v1.v[2], v2.v[2]),
			std::min(v1.v[3], v2.v[3]));
	}

	float Max() const
	{
		return std::max(x, std::max(y, std::max(z, w)));
	}

	float Min() const
	{
		return std::min(x, std::min(y, std::min(z, w)));
	}
};

// Matrix 4x4
class Matrix4 
{
public:
	union {
		float a[4][4];
		float m[16];
	};
	//constructors
	Matrix4()
	{
		for (int i = 0; i < 4; i++) 
		{
			for (int j = 0;j < 4;j++) 
			{
				if (i == j) a[i][j] = 1.0f;
				else a[i][j] = 0.0f;
			}
		}
	}

	Matrix4(float a00, float a01, float a02, float a03,
		float a10, float a11, float a12, float a13,
		float a20, float a21, float a22, float a23,
		float a30, float a31, float a32, float a33)
	{
		a[0][0] = a00; a[0][1] = a01; a[0][2] = a02; a[0][3] = a03;
		a[1][0] = a10; a[1][1] = a11; a[1][2] = a12; a[1][3] = a13;
		a[2][0] = a20; a[2][1] = a21; a[2][2] = a22; a[2][3] = a23;
		a[3][0] = a30; a[3][1] = a31; a[3][2] = a32; a[3][3] = a33;
	}

	Matrix4(const Matrix4& mtx)
	{
		for (int i = 0; i < 16; i++)
		{
			m[i] = mtx.m[i];
		}
	}

	Matrix4(float ia[4][4])
	{
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				a[i][j] = ia[i][j];
			}
		}
	}

	Matrix4(float im[16]) 
	{
		for (int i = 0; i < 16; i++)
		{
			m[i] = im[i];
		}
	}

	float& operator[] (int index)
	{
		return m[index];
	}

	Vec4 mul(const Vec4& v) const
	{
		return Vec4(
			(v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11]),
			(v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]));
	}

	Vec3 mulPoint(const Vec3& v) const
	{
		Vec3 v1 = Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]) + m[3],
			(v.x * m[4] + v.y * m[5] + v.z * m[6]) + m[7],
			(v.x * m[8] + v.y * m[9] + v.z * m[10]) + m[11]);
		return v1;
	}

	Vec3 mulVec(const Vec3& v) const
	{
		return Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10]));
	}

	Matrix4 mul(const Matrix4& matrix) const
	{
		Matrix4 ret;
		ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
		ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
		ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
		ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
		ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
		ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
		ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
		ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
		ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
		ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
		ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
		ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
		ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
		ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
		ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
		ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
		return ret;
	}

	Matrix4 operator* (const Matrix4& matrix) const
	{
		return mul(matrix);
	}

	Matrix4 transpose() const
	{
		Matrix4 transposed{ *this };
		for (int i = 0; i < 4; i++)
		{
			for (int j = i + 1; j < 4; j++)
			{
				std::swap(transposed.a[i][j], transposed.a[j][i]);
			}
		}
		return transposed;
	}

	Matrix4 invert() const
	{
		Matrix4 inv;
		inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
		inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
		inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
		inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
		inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
		inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
		inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
		inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
		inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
		inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
		inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
		inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
		inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
		inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
		inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
		inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
		float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
		if (det == 0) {
			// Handle this case
			assert(false && "Matrix is singular and cannot be inverted.");
			return Matrix4(); // Return identity matrix
		}
		det = 1.0f / det;
		for (int i = 0; i < 16; i++) {
			inv[i] = inv[i] * det;
		}
		return inv;
	}

	static Matrix4 translation(const Vec3& t)
	{
		Matrix4 m;
		m.a[0][3] = t.x;
		m.a[1][3] = t.y;
		m.a[2][3] = t.z;
		return m;
	}

	static Matrix4 scaling(const Vec3& s)
	{
		Matrix4 m;
		m.a[0][0] = s.x;
		m.a[1][1] = s.y;
		m.a[2][2] = s.z;
		return m;
	}

	// Rotations (angle in radians). cos/sin computed once and reused.
	static Matrix4 rotateX(float theta)
	{
		Matrix4 r;
		float c = std::cos(theta);
		float s = std::sin(theta);
		r.a[1][1] = c; r.a[1][2] = -s;
		r.a[2][1] = s; r.a[2][2] = c;
		return r;
	}

	static Matrix4 rotateY(float theta)
	{
		Matrix4 r;
		float c = std::cos(theta);
		float s = std::sin(theta);
		r.a[0][0] = c;  r.a[0][2] = s;
		r.a[2][0] = -s; r.a[2][2] = c;
		return r;
	}

	static Matrix4 rotateZ(float theta)
	{
		Matrix4 r;
		float c = std::cos(theta);
		float s = std::sin(theta);
		r.a[0][0] = c; r.a[0][1] = -s;
		r.a[1][0] = s; r.a[1][1] = c;
		return r;
	}

	static Matrix4 perspective(float fovY, float aspect, float nearZ, float farZ)
	{
		float f = 1.0f / std::tan(fovY / 2.0f);
		Matrix4 m;
		m.a[0][0] = f / aspect;
		m.a[1][1] = f;
		m.a[2][2] = farZ / (farZ - nearZ);
		m.a[2][3] = -1.0f * (farZ * nearZ) / (farZ - nearZ);
		m.a[3][2] = 1.0f;
		m.a[3][3] = 0.0f;//reset the default a33(1)
		return m;
	}

	static Matrix4 lookAt(const Vec3& from, const Vec3& to, const Vec3& up)
	{
		Vec3 forward{ (to - from).normalize() };
		Vec3 right{ up.Cross(forward).normalize() };
		Vec3 upNew{ forward.Cross(right).normalize() };

		Matrix4 m;
		for (int i = 0;i < 3;i++)
		{
			m.a[0][i] = right.v[i];
			m.a[1][i] = upNew.v[i];
			m.a[2][i] = forward.v[i];
		}
		m.a[0][3] = -1 * right.Dot(from);
		m.a[1][3] = -1 * upNew.Dot(from);
		m.a[2][3] = -1 * forward.Dot(from);
		return m;
	}
};

// Quaternion: (a, b, c) is the vector part, d is the scalar (w) part.
class Quaternion
{
public:
	union
	{
		struct { float a, b, c, d; };
		float q[4];
	};

	Quaternion() : a{ 0.0f }, b{ 0.0f }, c{ 0.0f }, d{ 1.0f }
	{
	}

	Quaternion(float ia, float ib, float ic, float id) : a{ ia }, b{ ib }, c{ ic }, d{ id }
	{
	}

	float magnitude() const
	{
		return std::sqrt(SQ(a) + SQ(b) + SQ(c) + SQ(d));
	}

	Quaternion conjugate() const
	{
		return Quaternion(-a, -b, -c, d);
	}

	float magnitudeSq() const
	{
		return SQ(a) + SQ(b) + SQ(c) + SQ(d);
	}

	Quaternion operator*(float s) const { return Quaternion(a * s, b * s, c * s, d * s); }
	Quaternion operator/(float s) const { return Quaternion(a / s, b / s, c / s, d / s); }
	Quaternion& operator*=(float s) { a *= s; b *= s; c *= s; d *= s; return *this; }
	Quaternion& operator/=(float s) { a /= s; b /= s; c /= s; d /= s; return *this; }
	Quaternion operator+(const Quaternion& o) const { return Quaternion(a + o.a, b + o.b, c + o.c, d + o.d); }
	Quaternion operator-() const { return Quaternion(-a, -b, -c, -d); }

	Quaternion normalize() const
	{
		float len = magnitude();
		if (len == 0.0f) return Quaternion();
		return *this / len;
	}

	Quaternion inverse() const
	{
		float lenSq = magnitudeSq();
		if (lenSq == 0.0f) return Quaternion();
		return conjugate() / lenSq;
	}

	Quaternion operator*(const Quaternion& o) const
	{
		return Quaternion(
			d * o.a + a * o.d + b * o.c - c * o.b,
			d * o.b - a * o.c + b * o.d + c * o.a,
			d * o.c + a * o.b - b * o.a + c * o.d,
			d * o.d - a * o.a - b * o.b - c * o.c
		);
	}

	Matrix4 toMatrix() const
	{
		float aa = a * a, bb = b * b, cc = c * c;
		float ab = a * b, ac = a * c, bc = b * c;
		float da = d * a, db = d * b, dc = d * c;
		return Matrix4(
			1.0f - 2.0f * (bb + cc), 2.0f * (ab - dc), 2.0f * (ac + db), 0.0f,
			2.0f * (ab + dc), 1.0f - 2.0f * (aa + cc), 2.0f * (bc - da), 0.0f,
			2.0f * (ac - db), 2.0f * (bc + da), 1.0f - 2.0f * (aa + bb), 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f
		);
	}

	static Quaternion rotationFromAxisAngle(Vec3 v, float theta)
	{
		v = v.normalize();
		float c = std::cos(theta / 2);
		float s = std::sin(theta / 2);
		return Quaternion(v.x * s, v.y * s, v.z * s, c);
	}

	// slerp
	static Quaternion slerp(const Quaternion& q1, const Quaternion& q2, float t)
	{
		float cosOmega = q1.a * q2.a + q1.b * q2.b + q1.c * q2.c + q1.d * q2.d;

		Quaternion q2s = q2;
		if (cosOmega < 0.0f)
		{
			q2s = -q2;
			cosOmega = -cosOmega;
		}

		if (cosOmega > 0.9995f)
		{
			return (q1 * (1.0f - t) + q2s * t).normalize();
		}

		float omega = std::acos(cosOmega);
		float sinOmega = std::sin(omega);
		float w1 = std::sin((1.0f - t) * omega) / sinOmega;
		float w2 = std::sin(t * omega) / sinOmega;
		return q1 * w1 + q2s * w2;
	}

	Vec3 rotate(const Vec3& p) const
	{
		Quaternion pq(p.x, p.y, p.z, 0.0f);
		Quaternion r = (*this) * pq * inverse();
		return Vec3(r.a, r.b, r.c);
	}

};

// Colour
class Colour
{
public:
	union
	{
		struct { float r, g, b, a; };
		float rgba[4];
	};

	Colour() : r{ 0.0f }, g{ 0.0f }, b{ 0.0f }, a{ 1.0f }
	{
	}

	Colour(float _r, float _g, float _b, float _a = 1.0f) : r{ _r }, g{ _g }, b{ _b }, a{ _a }
	{
	}

	Colour(unsigned char _r, unsigned char _g, unsigned char _b, unsigned char _a = 255) :
		r{ _r / 255.0f }, g{ _g / 255.0f }, b{ _b / 255.0f }, a{ _a / 255.0f }
	{
	}

	Colour operator+(const Colour& o) const { return Colour(r + o.r, g + o.g, b + o.b, a + o.a); }
	Colour operator*(const Colour& o) const { return Colour(r * o.r, g * o.g, b * o.b, a * o.a); }
	Colour operator*(float s) const { return Colour(r * s, g * s, b * s, a * s); }
	Colour operator/(float s) const { return Colour(r / s, g / s, b / s, a / s); }
};

