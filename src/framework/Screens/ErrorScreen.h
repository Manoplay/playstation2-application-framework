//
// Created by Alessandro Mascolo on 27/12/2026.
//

#ifndef PLAYSTATION2_APPLICATION_FRAMEWORK_ERRORSCREEN_H
#define PLAYSTATION2_APPLICATION_FRAMEWORK_ERRORSCREEN_H
#include "ScreenManager.h"
#include "../Renderables/Screen.h"
#include "Renderables/FontM.h"


class ErrorScreen: public Screen {
public:
    void PreUpdate() override;
    void Update(float dt) override;

    explicit ErrorScreen(ScreenManager *manager);
private:
    FontM _message;
};


#endif //PLAYSTATION2_APPLICATION_FRAMEWORK_ERRORSCREEN_H
