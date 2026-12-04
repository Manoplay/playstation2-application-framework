//
// Created by Alessandro Mascolo on 19/08/24.
//

#include <Renderables/Square.h>
#include <Renderables/Texture.h>
#include <ScreenManager.h>

class MainScreen : public Screen {
public:
  explicit MainScreen(ScreenManager *manager)
      : opX(1), opY(1), opA(1),
        bkg(0, 0, manager->GetGSGLobal()->Width, manager->GetGSGLobal()->Height,
            Colors::Red),
        x(0), y(0), alpha(1) {
    pafLogo = manager->EmitTextureRenderable("host:res/paf.tiff", 0, 0);
    Renderables = {&bkg, &pafLogo};
    w = manager->GetGSGLobal()->Width - pafLogo.GetWidth();
    h = manager->GetGSGLobal()->Height - pafLogo.GetHeight();
  }
  void Update(float dt) override {
    x += 60.0f * opX * dt;
    y += 60.0f * opY * dt;
    alpha += 0.6f * opA * dt;
    pafLogo.SetAlpha(alpha);
    pafLogo.Move(static_cast<int>(x), static_cast<int>(y));
  }

  void PreUpdate() override {
    if (x > w) {
      x = w;
      opX = -1;
    }
    if (x < 0) {
      x = 0;
      opX = 1;
    }
    if (y > h) {
      y = h;
      opY = -1;
    }
    if (y < 0) {
      y = 0;
      opY = 1;
    }
    if (alpha >= 1) {
      alpha = 1;
      opA = -1;
    }
    if (alpha <= 0) {
      alpha = 0;
      opA = 1;
    }
  }

private:
  int opX, opY, opA;
  int w;
  int h;
  Texture pafLogo;
  Square bkg;
  float x;
  float y;
  float alpha;
};

int main() {
  ScreenManager manager;
  MainScreen screen(&manager);
  manager.SwitchScreen(&screen);
  manager.Main();
}