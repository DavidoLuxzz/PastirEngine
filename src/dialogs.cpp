#include <components/dialogbox.hpp>

#define ADD_PAGE(i,msg) out_dialogs[i].pages.push_back(msg)

void dialogbox::_loadDialogs(dialog_t* out_dialogs) {
    // for (int i=0; i<NUM_GAME_DIALOGS; i++) {
    ADD_PAGE(0, "U redu je, znam da sam tata u ovome.\n\nbtw testing"); // test dialog
    ADD_PAGE(1, "Usamnjeni znak nekadasnjeg zivota.\n\nZasto ne bi pustio malo muzike?");
    ADD_PAGE(2, "E, evo gle tebe! ayo moo innit");
    ADD_PAGE(3, "'Oce l' bus ovaj do'azit' vise?!");
    // }
}