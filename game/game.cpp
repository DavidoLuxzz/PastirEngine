#include <game/game.hpp>
#include <iostream>
#include <components/display.hpp>
#include <logger.hpp>
#include <bank.hpp>
#include <asset_manager.hpp>
#include <sprite/Drawable.hpp>
#include <input.hpp>
#include <level/RoomLoader.hpp>
#include <components/utility.hpp>
#include <sprite/Player.hpp>
#include <level/Triggers.hpp>
#include <components/dialogbox.hpp>
#include <event.hpp>
#include <audio.hpp>
#include <allegro5/allegro_font.h>
#include <game/global.hpp>

#define rooms global::get().rooms

inline bool Game::isRoomChanging() const {
    return (Display::getCurrentDisplay()->isFading() && requestRoomID!=roomID);
}

#pragma region game::draw

void Game::debugText() {
    constexpr float __px_scale = 2.0f;
    Display::useCustomScale(__px_scale);

    Rectf playerHitbox = player.getHitbox();
    float2 pworldpos = player.getWorldPosition();

    al_draw_textf(font, al_map_rgb(255,255,255), 0, 0, 0, "Player hitbox: %.1f %.1f [%.0fx%.0f]", playerHitbox.min.x,playerHitbox.min.y, playerHitbox.size.x,playerHitbox.size.y);
    al_draw_textf(font, al_map_rgb(255,255,255), 0, 10.0f, 0, "Debug (show hitboxes): %s", global::get().f3?"true":"false");
    al_draw_textf(font, al_map_rgb(255,255,255), 0, 20.0f, 0, "Player worldpos: %.1f %.1f", pworldpos.x, pworldpos.y);

    Display::useScale();
}

void Game::draw() {
    Display::clear(0,0,0);

    // Draw room back layer
    rooms[roomID].drawBackLayer();
    // Draw player
    float2 shadowPos = {
        player.getScreenPosition().x+player.getScreenHitbox().size.x/2.0f,
        player.getScreenFeetY()-8.0f
    };
    al_draw_filled_ellipse(shadowPos.x,shadowPos.y,40.f,10.f, al_map_rgba(0,0,0,20));
    player.draw();
    // Draw room top layer
    rooms[roomID].drawTopLayer();

    // Show dialogbox (kada treba)
    if (dialogbox::isShowing()) dialogbox::draw();

    // Debug hitboxes
    if (global::get().f3) {
        for (const Drawable::DrawableData& drw : rooms[roomID].objects) {
            if (drw[Drawable::COMP_SOLID])
                drawRectf(Drawable::createHitbox(drw), al_map_rgb(255,255,50), rooms[roomID].getTranslate());
        }
        drawRectf(player.getHitbox(), al_map_rgb(50,255,50), rooms[roomID].getTranslate());
        for (int i=0; i<triggers::getThisRoomTriggerCount(); i++) {
            drawRectf(
                Trigger::createHitbox(triggers::get(i), rooms[roomID].getTranslate()),
                al_map_rgb(50,50,triggers::get(i)[Trigger::COMP_ACTION]!=event::NONE?255:50)
            );//, room.getTranslate());
        }
        for (const StaticEntity::EntityData& ent : rooms[roomID].entities) {
            drawRectf(StaticEntity::createHitbox(ent),
                al_map_rgb(50,50,255), rooms[roomID].getTranslate());
        }
        debugText();
    }

    Display::getCurrentDisplay()->drawFade();
    Display::swapBuffers();
}

#pragma endregion

#pragma region game::handleEvents

void Game::handleEvents() {
    ALLEGRO_EVENT evt;
    while (Display::getCurrentDisplay()->getEventQueue().popNext(&evt)) {
        if (evt.type==ALLEGRO_EVENT_DISPLAY_CLOSE) {
            global::get().running = false;
            return;
        }
        if (evt.type==ALLEGRO_EVENT_KEY_DOWN) switch (evt.keyboard.keycode) {
            case ALLEGRO_KEY_ESCAPE: {
                global::get().running = false;
                return;
            };
            case ALLEGRO_KEY_SPACE: {
                dialogbox::show(!dialogbox::isShowing());
                break;
            }
            case ALLEGRO_KEY_G:
                global::get().f3 ^= true;
                break;
            case ALLEGRO_KEY_R: {
                loadRooms();
                bank::destroyAll();
                loadAssets();
                break;
            }
            case ALLEGRO_KEY_Q:
                player.setInvincible(!player.isInvincible());
                break;
            case ALLEGRO_KEY_ENTER:
            case ALLEGRO_KEY_Z:
                if (dialogbox::isShowing()) dialogbox::hide();
                else ___zPressedThisFrame = true;
                break;
            case ALLEGRO_KEY_X:
                break;
            default:
                break;
        }
    }
}

#pragma endregion

#pragma region game::update

void Game::game_move(float dx, float dy, float ms) {
    // Move player
    player.move(dx,dy,ms);

    // Adjust camera
    rooms[roomID].position(player.getWorldCenter());
    player.positionRoom(rooms[roomID].getTranslate());
}

void Game::immidiatelyChangeRoom() {
    rooms[roomID].disableControllers();
    rooms[requestRoomID].enableControllers();
    roomID = requestRoomID;
    triggers::prepare(roomID);
    // player.setRoom(&rooms[roomID]);
    player.setWorldPosition(requestPlayerCoords);
}
void Game::update(double ms){
    Display* display = Display::getCurrentDisplay();
    keyboard::fetchKeyboardState();
    if (!(dialogbox::isShowing()||isRoomChanging())) updateMovement(ms);
    player.update(ms);
    display->update(ms);
    dialogbox::update(ms);
    audio::update(ms);
    if (display->isFading()) {
        // printf("Display fade: %d\n", display->getFadeFrame());
        if (isRoomChanging())
        if (display->getFadeFrame()==display->getFadeCycleCount()/2) {
            immidiatelyChangeRoom();
            player.activateSuperDash(false);
            game_move(0.0f,0.0f,ms);
            __roomChangeTime = 1000.f;
        }
    }
    for (std::unique_ptr<RoomController>& rc : rooms[roomID].controllers) {
        rc->update(ms);
    }
    ___zPressedThisFrame = false;
}
void Game::updateMovement(double ms) {
    if ((roomID==2||roomID==0) && __roomChangeTime>=0.f) {
        game_move(player.getSpeed()/2.f, 0.f, ms);
        __roomChangeTime-=ms;
        return;
    }
    // if (requestRoomID != roomID) immidiatelyChangeRoom();
    float dx = (keyboard::keyDown(ALLEGRO_KEY_RIGHT) - keyboard::keyDown(ALLEGRO_KEY_LEFT))
                * player.getSpeed();
    float dy = (keyboard::keyDown(ALLEGRO_KEY_DOWN)  - keyboard::keyDown(ALLEGRO_KEY_UP))
                * player.getSpeed();

    float speedmul = (keyboard::keyDown(ALLEGRO_KEY_C)&&player.isUsingNikes())? 1.5f:1.0f;


    
    player.setSpeedMul(speedmul);
    player.setCrouching(keyboard::keyDown(ALLEGRO_KEY_X));
    game_move(dx,dy,ms);

    triggers::check_update();
}

#pragma endregion


#pragma region game::init
#pragma region Assets

#define LUKA_ASSERT0(x) if (x) return -1;
#define LUKA_ASSERT1(x) if (x<0) return -1;


int Game::loadAssets() {
    int commonFlags = ALLEGRO_MAG_LINEAR | ALLEGRO_MIN_LINEAR | ALLEGRO_MIPMAP;
    /* Bank loading */{
        bank::tileset::init(bank::tileset::NUM_KNOWN_BANKS);
        // Map drawables
        bank::tileset::getBank(bank::tileset::MAP_DRAWABLES).loadTexture("drawables.png", ALLEGRO_VIDEO_BITMAP | commonFlags);
        bank::tileset::getBank(bank::tileset::MAP_DRAWABLES).loadTileRects("drawable_rects.txt");
        // Map drawables, stari iz Sheepa
        bank::tileset::getBank(bank::tileset::MAP_DRAWABLES_OLD).loadTexture("drawabless.png", ALLEGRO_VIDEO_BITMAP);
        bank::tileset::getBank(bank::tileset::MAP_DRAWABLES_OLD).loadTileRects("drawable_rectss.txt");
        // Player tilesheet
        bank::tileset::getBank(bank::tileset::PLAYER).loadTexture("player.png", commonFlags);
        bank::tileset::getBank(bank::tileset::PLAYER).loadTileRects("player_rects.txt");
        // Pastir tilesheet
        bank::tileset::getBank(bank::tileset::PASTIR).loadTexture("pastir.png", commonFlags);
        bank::tileset::getBank(bank::tileset::PASTIR).loadTileRects("pastir_rects.txt");
        // Dialog box
        bank::tileset::getBank(bank::tileset::DIALOG_BOX).loadTexture("dialog_box.png");
        bank::tileset::getBank(bank::tileset::DIALOG_BOX).registerTile({{0,0},{236,128}});

        // Entities
        bank::tileset::getBank(bank::tileset::ENTITY0).loadTexture("nike_shoes.png");
        bank::tileset::getBank(bank::tileset::ENTITY0).registerTile({{0,0},{100,65}});
        // Piza
        bank::tileset::getBank(bank::tileset::PIZA).loadTexture("piza.png");
        bank::tileset::getBank(bank::tileset::PIZA).registerTile({{0,0},{40,81}});
        // Gramofon
        bank::tileset::getBank(bank::tileset::GRAMOFON).loadTexture("gramofon.png");
        bank::tileset::getBank(bank::tileset::GRAMOFON).registerTile({{0,0},{158,210}});
        // Sheep
        bank::tileset::getBank(bank::tileset::SHEEP).loadTexture("sheep_right.png");
        bank::tileset::getBank(bank::tileset::SHEEP).registerTile({{0,0},{24,20}});
        // Nezadovoljni gradjanin
        bank::tileset::getBank(bank::tileset::NEZADOVOLJNI_GRADJANIN).loadTexture("nezadovoljni_gradjanin.png", commonFlags);
        bank::tileset::getBank(bank::tileset::NEZADOVOLJNI_GRADJANIN).registerTile({{0,0},{428,634}});
    }
    return 0;
}
int Game::loadRooms() {
    for (int i=0; i<NUM_ROOMS; i++) {
        LUKA_ASSERT0(room_loader::load(i)); // .txt
        room_loader::swapData(rooms[i]);
    }

    if (triggers::load()) {
        printf("Problem loading triggers\n");
    }
    triggers::prepare(roomID);
    // std::cout << triggers::get(0)[Trigger::COMP_X] << std::endl;
    return 0;
}

void initPlayer() {
    Game* game = Game::getGame();
    Player& player = game->player;
    player.setTexturesBankType(bank::TILESET);
    player.setTexturesBankID(bank::tileset::PLAYER);
    // player.setScale(0.5f);
    player.setSpriteScale({3.f,3.f}); // za pixel je 3
    //player.setCenter(WINDOW_WIDTH/2.0f, WINDOW_HEIGHT/2.0f);
    //player.setWorldPosition(player.getPosition());
    player.setWorldPosition({400.0f, 400.0f});
    player.useNikes(true);
    // player.setWorldPosition({0.0f,0.0f});
    // player.setRoom(&game->rooms[game->roomID]);
    game->game_move(0.f,0.f,0.f); // init step, positioning
}

int Game::init(){
    font = al_create_builtin_font();
    LUKA_ASSERT0(loadAssets());
    LUKA_ASSERT0(loadRooms());
    initPlayer();
    LUKA_ASSERT0(dialogbox::init());
    LUKA_ASSERT0(audio::init());

    dialogbox::setVoice(audio::Sound::VOICE01);

    // dialogbox::setText("Hallo!!");
    // dialogbox::show();

    return 0;
}

#pragma endregion
#pragma region game::clean
void Game::clean(){
    logger::info("Cleaning game components...");

    bank::destroyAll();
}
#pragma endregion


bool Game::isZPressed() {
    return keyboard::keyDown(ALLEGRO_KEY_Z) || keyboard::keyDown(ALLEGRO_KEY_ENTER);
}
bool Game::isZPressedThisFrame() {
    return ___zPressedThisFrame;
}



Game* ____game;

void Game::makeCurrent(Game* _gm) {
    ____game = _gm;
}
Game* Game::getGame() {
    return ____game;
}