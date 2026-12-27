//
// Created by Alessandro Mascolo on 27/12/2026.
//

#include "ErrorScreen.h"

void ErrorScreen::PreUpdate() {
    // No input required
}

void ErrorScreen::Update(float dt) {
    // No update required
}

ErrorScreen::ErrorScreen(ScreenManager *manager) {
    bkColor = Colors::Red;
    _message = manager->EmitFontMRenderable("ERROR\nInvalid program", 10, 10);
    Renderables.push_back(&_message);
}
