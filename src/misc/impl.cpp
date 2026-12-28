#include <data_types.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>

float2 operator+(float2 a, float2 b) {
    return {a.x+b.x, a.y+b.y};
}
float2 operator-(float2 a, float2 b) {
    return {a.x-b.x, a.y-b.y};
}
float2 operator*(float2 a, float scale) {
    return {a.x*scale, a.y*scale};
}
float2 operator*(float2 a, float2 b) {
    return {a.x*b.x, a.y*b.y};
}
float2 operator/(float2 a, float scale) {
    return {a.x/scale, a.y/scale};
}
float2 operator/(float2 a, float2 b) {
    return {a.x/b.x, a.y/b.y};
}

float2 operator-(float2 a) {
    return {-a.x, -a.y};
}

float2& operator+=(float2& a, float2 b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}
float2& operator-=(float2& a, float2 b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
}
float2& operator*=(float2& a, float scale) {
    a.x *= scale;
    a.y *= scale;
    return a;
}
float2& operator*=(float2& a, const float2& b) {
    a.x *= b.x;
    a.y *= b.y;
    return a;
}
float2& operator/=(float2& a, float scale) {
    a.x /= scale;
    a.y /= scale;
    return a;
}
float2& operator/=(float2& a, const float2& b) {
    a.x /= b.x;
    a.y /= b.y;
    return a;
}
bool operator==(const float2& a, const float2& b) {
    return (intensity(a-b)<0.0001f);
}


float2 normalized(const float2 a) {
    float c = hypotf(a.x, a.y);
    if (c==0.0f) return a*0.0f;
    return a/c;
}
void normalize(float2& a) {
    float c = hypotf(a.x,a.y);
    if (c==0.0f) a *= 0.0f;
    else a /= hypotf(a.x,a.y);
}
float intensity(const float2& a) {
    return hypotf(a.x,a.y);
}
float2 randomVector(float maxv) {
    std::srand(std::time(NULL));
    float2 vec = {
        maxv * static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX),
        maxv * static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX)
    };
    return vec;
}





float brght(float percent, float sharpness) {
    return powf(percent, sharpness);
}
float dim(float percent, float sharpness) {
    return 1.0f - powf(1.0f-percent, sharpness);
}
