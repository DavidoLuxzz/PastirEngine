#include <level/Room0Controller.hpp>
#include <iostream>
#include <allegro5/allegro_primitives.h>
#include <level/Room.hpp>
#include <game/global.hpp>
#include <game/game.hpp>
#include <level/Triggers.hpp>

#define THIS_ROOM (global::get().rooms[Game::getGame()->roomID])
#define player Game::getGame()->player

Room0Controller::Room0Controller() {
    init();
}

void Room0Controller::init() {
    printf("Initialized controller (room0)\n");
    smoke.init({500.f,400.f}, 100.f, 20);
}

void Room0Controller::enter() {
}

void Room0Controller::exit() {
}

Room0Controller::~Room0Controller() {
    exit();
    printf("Room0Controller instance disabled\n");
}

void Room0Controller::update(double ms) {
    smoke.update(ms);
}

void Room0Controller::draw(const Drawable::DrawableData& data, float2& _translate) {
    float2 translate = _translate;
    static constexpr float damp = 0.02f;
    static constexpr float boost = 0.02f; // 0 - 1.0

    // if (data[Drawable::COMP_GROUP]==1) translate *= (damp);
    // if (data[Drawable::COMP_GROUP]==2) translate *= (damp+0.01f);
    // if (data[Drawable::COMP_GROUP]==3) translate *= (damp+0.025f);
    // if (data[Drawable::COMP_GROUP]==4) translate *= (damp+0.04f);

    if (data[Drawable::COMP_GROUP]) {
        translate *= (damp+boost*(5-data[Drawable::COMP_GROUP]));
    }

    Drawable::drawData(data, translate);
}

void Room0Controller::drawBackLayer() {    
}
void Room0Controller::drawTopLayer() {
    smoke.draw();
}

void Room0Controller::func0(void* args, int argc) {}
void Room0Controller::func1(void* args, int argc) {}
void Room0Controller::func2(void* args, int argc) {}
void Room0Controller::func3(void* args, int argc) {}