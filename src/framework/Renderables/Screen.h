//
// Created by Alessandro Mascolo on 23/06/24.
//

#ifndef PS2APP_SCREEN_H
#define PS2APP_SCREEN_H

#include "Color.h"
#include "Renderable.h"
#include <vector>

class Screen : public Renderable {
public:
  virtual void PreUpdate() = 0;
  virtual void Update(float dt) = 0;
  void Render(GSGLOBAL *gsGlobal) override;
  [[nodiscard]] unsigned long GetBackgroundColor() const;

protected:
  std::vector<Renderable *> Renderables = {};
  unsigned long bkColor = Colors::White;
};

#endif // PS2APP_SCREEN_H
