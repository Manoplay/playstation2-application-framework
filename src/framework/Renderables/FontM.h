//
// Created by Alessandro Mascolo on 23/06/24.
//

#ifndef PS2APP_FONTM_H
#define PS2APP_FONTM_H

#include "Color.h"
#include "Renderable.h"
#include <string>

class FontM : public Renderable {
public:
  void Render(GSGLOBAL *) override;
  FontM(GSFONTM *fontM, int x, int y, std::string message,
        unsigned long color = Colors::Black);
  void Move(int x, int y);
  void SetText(std::string newText);
  FontM() = default;

private:
  GSFONTM *gsfontm = nullptr;
  int x = 0;
  int y = 0;
  unsigned long color = Colors::Black;
  std::string message{};
};

#endif // PS2APP_FONTM_H
