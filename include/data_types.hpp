#pragma once
#ifndef __DATA_TYPES_HPP
#define __DATA_TYPES_HPP

template<typename T>
struct vec2 {
    T x,y;
};
#define ZERO_VECTOR {0,0}
typedef vec2<float> float2;
typedef vec2<int> int2;
typedef vec2<unsigned int> uint2;

static constexpr float2 ZERO_FLOAT2 = ZERO_VECTOR;
static constexpr float2 ZERO_INT2 = ZERO_VECTOR;
static constexpr float2 ZERO_UINT2 = ZERO_VECTOR;
float2 randomVector(float max);

template<typename T>
struct vec3 {
    union { T x,r; };
    union { T y,g; };
    union { T z,b; };
};
typedef vec3<float> float3;
typedef vec3<int> int3;
typedef vec3<unsigned int> uint3;

// defined in misc/
float2 operator+(float2 a, float2 b);
float2 operator-(float2 a, float2 b);
float2 operator*(float2 a, float scale);
float2 operator*(float2 a, float2 b);
float2 operator/(float2 a, float scale);
float2 operator/(float2 a, float2 b);
float2& operator+=(float2& a, float2 b);
float2& operator-=(float2& a, float2 b);
float2& operator*=(float2& a, float scale);
float2& operator*=(float2& a, const float2& b);
float2& operator/=(float2& a, float scale);
float2& operator/=(float2& a, const float2& b);
bool operator==(const float2& a, const float2& b);

float2 operator-(float2 a);

/// @brief Length = hypotf(vx,vy)
float2 normalized(const float2);
void normalize(float2&);
float intensity(const float2&);

template <typename T>
inline bool between(T x, T a1, T a2) {
    return (a1>=x && x>=a2) || (a2>=x && x>=a1);
}



template<typename T>
struct Rect {
    vec2<T> min;
    vec2<T> size;

    template <typename Q>
    inline explicit operator Rect<Q>() const {
        return {{(Q)min.x,(Q)min.y},{(Q)size.x,(Q)size.y}};
    }

    inline bool contains(const vec2<T>& a) const {
        return (min.x<=a.x && min.y<=a.y) && (a.x<=(min.x+size.x) && a.y<=(min.y+size.y));
    }
    inline bool contains(T x, T y) const {
        return (min.x<x && min.y<y) && (x<(min.x+size.x) && y<(min.y+size.y));
    }
    inline bool intersects(const Rect<T>& rect) const {
        bool onX=false, onY=false;
        // 1D (x)
        onX = (
            between(rect.min.x,  min.x, min.x+size.x) || 
            between(rect.min.x+rect.size.x,  min.x, min.x+size.x) ||
            between(min.x,  rect.min.x, rect.min.x+rect.size.x) || 
            between(min.x+size.x,  rect.min.x, rect.min.x+rect.size.x)
        );
        // 1D (y)
        onY = (
            between(rect.min.y,  min.y, min.y+size.y) || 
            between(rect.min.y+rect.size.y,  min.y, min.y+size.y) ||
            between(min.y,  rect.min.y, rect.min.y+rect.size.y) || 
            between(min.y+size.y,  rect.min.y, rect.min.y+rect.size.y)
        );
        return onX && onY;
    }
    inline bool small() const {
        return ((size.x <= (T)0.1) && (size.y <= (T)0.1));
    }
};
typedef Rect<float> Rectf;
typedef Rect<int> Recti;
typedef Rect<unsigned int> Rectu;

// Circle
template <typename T>
struct Circle {
    vec2<T> center;
    T radius;


    template <typename Q>
    inline explicit operator Circle<Q>() const {
        return {{(Q)center.x, (Q)center.y}, (Q)radius};
    }

    inline bool contains(const vec2<T>& a) const {
        return contains(a.x,a.y);
    }
    inline bool contains(T x, T y) const {
        return hypotf(x-center.x, y-center.y)<radius;
    }
    inline bool intersects(const Circle<T>& c) const {
        return hypotf(c.center.x-center.x, c.center.y-center.y)<(c.radius+radius);
    }
    inline bool small() const {
        return radius <= (T)0.05;
    }
};
typedef Circle<float> Circf;
typedef Circle<int> Circi;
typedef Circle<unsigned int> Circu;



////////// funkcije 

float brght(float percent, float sharpness);
float dim(float percent, float sharpness);


#endif
