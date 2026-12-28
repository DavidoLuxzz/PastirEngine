#include <smoke.hpp>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <game/game.hpp>
#include <iostream>

// pV = nRT.  n - br. molekula;  V = hS, h≈1, S - povrsina (2D);  R - konstanta;  T - temperatura


void Smoke::init(float2 spwn, float optP, int mxPuffs) {
    difuzija = optP;
    maxPuffs = mxPuffs;
    puffs.resize(mxPuffs);
    for (int i=0; i<mxPuffs; i++) {
        puffs[i].radius = 10.f;
        puffs[i].coords = spwn;
        puffs[i].velo = ZERO_VECTOR;
    }
}

void Smoke::update(double ms) {
    // spreading simulation ...
    // Za ceo smoke: pV = nRT,  p=F/S, V=Sh
    // (F/S)*S*h = nRT
    // F*h = nRT
    // ---------
    // Za jedan mol: F = ∑Fi
    for (int i=0; i<maxPuffs; i++) {
        float2 sumF = ZERO_FLOAT2;
        for (int j=0; j<maxPuffs; j++) {
            if (i==j) continue;

            float2 BA = puffs[i].coords-puffs[j].coords; // obrnuti vektor iz B u A
            if (BA==ZERO_FLOAT2) {
                float2 rand = randomVector(1.0f);
                puffs[i].coords += rand; // immidiately
                sumF += rand;
            }

            float2 T = puffs[j].coords + normalized(BA)*difuzija;
            float2 AT = T-puffs[i].coords;

            float2 F = normalized(AT) * 0.01f * fabsf(difuzija-intensity(BA));
            sumF += F;
        }
        // add to vec
        puffs[i].velo += sumF;
        static constexpr float maxVelo = 0.05f;
        if (intensity(puffs[i].velo) > maxVelo) {
            normalize(puffs[i].velo);
            puffs[i].velo *= maxVelo;
        }
    }
    // movement update
    for (int i=0; i<maxPuffs; i++) {
        puffs[i].coords += puffs[i].velo*ms;
    }
}

void Smoke::draw() const {
    int pid = 0;
    for (const Puff& puff : puffs) {
        al_draw_filled_circle(
            puff.coords.x,puff.coords.y,
            puff.radius,
            al_map_rgba(100+(int)intensity(puff.velo),100,100,100)
        );
        al_draw_textf(Game::getGame()->font, al_map_rgb(200,200,100), 10.f,10.f+10.f*pid,0, "Puff (%d): %.2f %.2f", pid, puff.coords.x,puff.coords.y);
        pid++;
    }
}


void Smoke::spawn(float2 sp) {
    for (int i=0; i<puffs.size(); i++)
        puffs[i].coords = sp;
}