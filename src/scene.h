#pragma once
#include <cmath>
#include <cstdint>
#include <vector>
#include <algorithm>
struct V {
    float x=0,y=0,z=0;
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator*(float s) const {return {x*s,y*s,z*s};}
    V operator/(float s) const {return *this*(1/s);}
    V& operator+=(V b) {return *this=*this+b;}
    V& operator-=(V b) {return *this=*this-b;}
};
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a/std::max(1e-6f,len(a));}
inline V forward(float yaw){return {sinf(yaw),0,-cosf(yaw)};}
inline V right(float yaw){return {cosf(yaw),0,sinf(yaw)};}
inline V rotateY(V p,float yaw){return right(yaw)*p.x+V{0,p.y,0}-forward(yaw)*p.z;}
using Color=uint32_t; // 0xRRGGBB sRGB
enum Mat {PLAIN,ASPHALT,CONCRETE,GLASS,METAL,PAINT, LIGHT, WINDOW, BRICK, LEAF, WATER, RUBBER, GRASS, SHADOW, DARKGLASS};
// WINDOW tiled office facade, GLASS reflective opaque, DARKGLASS transparent windshield
struct Vertex {V pos,normal; uint8_t r,g,b,mat;};
struct Batch {
    std::vector<Vertex> vertices;
    void tri(V a,V b,V c,Color color, Mat m=PLAIN);
    void smooth(V a,V b,V c,V na,V nb,V nc,Color color,Mat m=PLAIN);
    void quad(V a,V b,V c,V d,Color color,Mat m=PLAIN);
    void box(V center,V size,Color color,Mat m=PLAIN,float yaw=0);
    void beam(V a,V b,float width,Color color,Mat m=PLAIN);
    void append(const Batch& other);
};
