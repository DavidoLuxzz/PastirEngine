#pragma once
#ifndef __DIALOGBOX_HPP
#define __DIALOGBOX_HPP

#include <string>
#include <vector>
#include <animation.hpp>

#define MAX_DIALOG_PAGES 10
#define NUM_GAME_DIALOGS 10
#define MODIFIABLE_DIALOG_ID 0

namespace dialogbox {
    struct dialog_t {
        std::vector<std::string> pages;

        constexpr inline dialog_t(){}
        dialog_t(const dialog_t&) = delete;
        void operator=(const dialog_t& d) = delete;

        inline dialog_t(int numPg) {
            pages.reserve(numPg);
        }
        inline std::string& operator[](int i) {
            return pages[i];
        }
    };

    /**
     * Initializes the dialog box.
     * Uglavnom Loads texture i init sve dialoge.
     */
    int init();
    /// Will be defined in dialogs.cpp
    void _loadDialogs(dialog_t* out_dialogs);

    void show(bool t=true);
    void hide();
    bool isShowing();

    void setVoice(int soundID);

    void setText(const std::string);
    void setDialog(int);
    const dialog_t& getDialog(int dialogID);

    void draw();
    void update(double ms);
} // namespace dialogbox


#endif