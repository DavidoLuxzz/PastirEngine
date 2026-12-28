#pragma once
#ifndef __ROOM0_CONTROLLER_HPP
#define __ROOM0_CONTROLLER_HPP
#include <level/RoomController.hpp>
#include <sprite/Drawable.hpp>
#include <data_types.hpp>
#include <allegro5/allegro_primitives.h>
#include <smoke.hpp>

class Room0Controller : public RoomController {
    int timer = 0;
    
    Smoke smoke;
public:

    Room0Controller();

    void init() override;
    void update(double) override;
    void draw(const Drawable::DrawableData&, float2&) override;
    void drawTopLayer() override;
    void drawBackLayer() override;
    /// @brief Called on room enter
    void enter() override;
    /// @brief Called on room exit
    void exit() override;

    void func0(void* args, int argc) override;
    void func1(void* args, int argc) override;
    void func2(void* args, int argc) override;
    void func3(void* args, int argc) override;

    ~Room0Controller() override;
};



#endif