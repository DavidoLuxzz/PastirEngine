#pragma once
#ifndef __SMOKE_HPP
#define __SMOKE_HPP

#include <data_types.hpp>
#include <vector>

// Smoke component, molekul
struct Puff {
    float radius;
    float2 coords;
    float2 velo;
};

class Smoke {
public:

    int maxPuffs;
    std::vector<Puff> puffs;
    // da se molekuli ne razdvajaju previse,
    // tj. da se molekuli drze zajedno
    float difuzija; // p=0Pa => molekuli se razdvajaju beskonacno

    void init(float2 spawn, float optPressure, int maxpuffs);

    void spawn(float2);

    void update(double ms);

    void draw() const;
};


#endif