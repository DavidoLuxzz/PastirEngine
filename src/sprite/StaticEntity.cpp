#include <sprite/StaticEntity.hpp>
#include <iostream>

StaticEntity::StaticEntity() {
    static constexpr bank::TextureInfo nikeTex = {
        .bankType = bank::TILESET,
        .bankID = bank::tileset::ENTITY0,
        .tileID = 0
    };
    setTexture(nikeTex);
    setScale(0.25f);
}

StaticEntity::StaticEntity(const EntityData& _data) {
    setPosition(_data[COMP_X]/4.0f, _data[COMP_Y]/4.0f);
    const bank::TextureInfo nikeTex = {
        .bankType = bank::TILESET,
        .bankID = bank::tileset::ENTITY0,
        .tileID = _data[COMP_TEXTURE]
    };
    setTexture(nikeTex);
}

Rectf StaticEntity::getHitbox() const {
    float2 size = {(float) texInfo.tileRect.size.x,(float) texInfo.tileRect.size.y};
    if (texInfo.bankType == bank::TILESET){
        size.x = bank::tileset::getBank(texInfo.bankID).getTile(texInfo.tileID).size.x;
        size.y = bank::tileset::getBank(texInfo.bankID).getTile(texInfo.tileID).size.y;
    }
    Rectf hitbox = {
        getPosition(), size * scale
    };
    return hitbox;
}


#include <components/display.hpp>
#include <game/game.hpp>

void StaticEntity::drawData(const EntityData& data, float2 translate) {
    ALLEGRO_BITMAP* bitmap = bank::tileset::getBank(banks[data[COMP_TEXTURE]])
                                .getTexture()
                                .getAllegroBitmap();
    if (!bitmap) return;
    Rectu rect = bank::tileset::getBank(banks[data[COMP_TEXTURE]]).getTile(0);

    float PIXEL_SCALE = Display::getPixelScale();

    // full translated position
    float2 pos = {  static_cast<float>(data[COMP_X])/DEFAULT_PIXEL_SCALE + translate.x,
                    static_cast<float>(data[COMP_Y])/DEFAULT_PIXEL_SCALE + translate.y  };
    // float angle = degreesToRadians(static_cast<float>(data[COMP_ANGLE]));
    static constexpr float angle = 0.0f;

    //std::cout << "Ent Pos: " << pos.x << ", " << pos.y << std::endl;

    float2 scale = {static_cast<float>(data[COMP_SCALEX])/100.0f, static_cast<float>(data[COMP_SCALEY])/100.0f};
    // bounce animation
    float facx = al_get_time()*5.f;
    facx += 1.f*data[COMP_SPEC4]; // add bounce RNG
    static constexpr float max_bounce = 0.02f;
    float factor = max_bounce*(1.0f-sinf(facx)); // factor

    float pre = ((float)rect.size.y)*scale.y;
    scale.y = scale.y*(1.0f-factor);
    pos.y -= ((float)rect.size.y)*scale.y-pre;

    // scale.x = 1.0f;
    // scale.y = 1.0f;
    // float3 hsb ={   static_cast<float>(data[COMP_TINT_HUE])/180.0f,
                //     0.5f+static_cast<float>(data[COMP_TINT_SATURATION])/100.0f,
                //     1.5f+static_cast<float>(data[COMP_TINT_BRIGHTNESS])/200.0f
                // };

    // final draw with calculated parameters
    al_draw_tinted_scaled_bitmap(
        bitmap, al_map_rgba(255,255,255,data[COMP_SPEC3]),
        (float) rect.min.x, (float) rect.min.y,
        (float) rect.size.x, (float) rect.size.y,
        pos.x, pos.y,
        ((float)rect.size.x)*scale.x, ((float)rect.size.y)*scale.y,
        0
    );
}

Rectf StaticEntity::createHitbox(const EntityData& data, float2 translate) {
    // Rectu tile = bank::tileset::getBank(banks[data[COMP_TEXTURE]]).getTile(0);
    // Drawable::worldCoordinates(2) radi za sve: position/DEFAULT_PIXEL_SCALE
    float2 coords = Drawable::worldCoordinates(data[COMP_X],data[COMP_Y]);
    float2 scale = {data[COMP_SCALEX]/100.0f, data[COMP_SCALEY]/100.0f};

    Recti hb = {{data[COMP_HITBOX_X],data[COMP_HITBOX_Y]},{data[COMP_HITBOX_WIDTH],data[COMP_HITBOX_HEIGHT]}};
    coords += Drawable::worldCoordinates(hb.min.x,hb.min.y)*scale;

    Rectf hitbox = {
        {coords.x+translate.x, coords.y+translate.y + hb.size.y*scale.y /2},
        {hb.size.x*scale.x, hb.size.y*scale.y * 2/4}
    };
    return hitbox;
}

float StaticEntity::getFeetY(const EntityData& data) {
    return data[COMP_Y]/DEFAULT_PIXEL_SCALE + bank::tileset::getBank(banks[data[COMP_TEXTURE]]).getTile(0).size.y * data[COMP_SCALEY] / 100.0f;
}