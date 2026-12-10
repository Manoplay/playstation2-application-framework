//
// Created by Alessandro Mascolo on 01/07/24.
//

#include "Texture.h"
#include "Color.h"
#include "System.h"
#include <algorithm>
#include <cmath>
#include <gsKit.h>
#include <gsToolkit.h>

void Texture::Render(GSGLOBAL *gsGlobal) {
  if (gsglobal == nullptr || gsGlobal == nullptr || texture.Mem == nullptr ||
      texture.Width == 0 || texture.Height == 0) {
    return;
  }
  gsKit_TexManager_bind(gsGlobal, &texture);
  gsKit_set_primalpha(gsGlobal, GS_SETREG_ALPHA(0, 1, 0, 1, 0), 0);
  gsKit_set_test(gsGlobal, GS_ATEST_OFF);
  gs_rgbaq_t color;
  color.rgbaq = Colors::TextureColor;
  const float clampedAlpha = std::clamp(alpha, 0.0f, 1.0f);
  color.components.a = static_cast<u8>(std::floor(clampedAlpha * 128.0f));
  const float v1 = flipY ? static_cast<float>(texture.Height) : 0.0f;
  const float v2 = flipY ? 0.0f : static_cast<float>(texture.Height);
  gsKit_prim_sprite_texture(gsGlobal, &texture, x, // X1
                            y,                     // Y1
                            0.0f,                  // U1
                            v1,                    // V1
                            texture.Width + x,     // X2
                            texture.Height + y,    // Y2
                            texture.Width,         // U2
                            v2,                    // V2
                            3, color.rgbaq)
  gsKit_set_primalpha(gsGlobal, GS_BLEND_BACK2FRONT, 0);
}

Texture::Texture(GSGLOBAL *gsGlobal, const char *path, TextureType type, int x,
                 int y)
    : gsglobal(gsGlobal), x(x), y(y) {
  if (gsglobal != nullptr) {
    registerResource();
  }
  texture.Delayed = true;
  auto *xpath = const_cast<char *>(path);
  int status = -1;
  switch (type) {
  case PNG:
    status = gsKit_texture_png(gsGlobal, &texture, xpath);
    break;
  case BMP:
    status = gsKit_texture_bmp(gsGlobal, &texture, xpath);
    break;
  case JPEG:
    status = gsKit_texture_jpeg(gsGlobal, &texture, xpath);
    break;
  case RAW:
    status = gsKit_texture_raw(gsGlobal, &texture, xpath);
    break;
  case TIFF:
    status = gsKit_texture_tiff(gsGlobal, &texture, xpath);
    flipY = true;
    break;
  }
  if (status < 0 || texture.Mem == nullptr) {
    texture = {};
    w = 0;
    h = 0;
    return;
  }
  w = texture.Width;
  h = texture.Height;
}

Texture::Texture() = default;

Texture::Texture(Texture &&other) noexcept
    : gsglobal(other.gsglobal), texture(other.texture), x(other.x), y(other.y),
      w(other.w), h(other.h), alpha(other.alpha), flipY(other.flipY) {
  const bool wasRegistered = other.registered;
  other.unregisterResource();
  other.gsglobal = nullptr;
  other.texture = {};
  other.w = 0;
  other.h = 0;
  other.flipY = false;
  if (wasRegistered) {
    registerResource();
  }
}

Texture &Texture::operator=(Texture &&other) noexcept {
  if (this == &other) {
    return *this;
  }
  Close();
  unregisterResource();

  gsglobal = other.gsglobal;
  texture = other.texture;
  x = other.x;
  y = other.y;
  w = other.w;
  h = other.h;
  alpha = other.alpha;
  flipY = other.flipY;

  const bool wasRegistered = other.registered;
  other.unregisterResource();
  other.gsglobal = nullptr;
  other.texture = {};
  other.w = 0;
  other.h = 0;
  other.flipY = false;

  if (wasRegistered) {
    registerResource();
  }
  return *this;
}

void Texture::Move(int x, int y) {
  this->x = x;
  this->y = y;
}

unsigned int Texture::GetWidth() const { return w; }

unsigned int Texture::GetHeight() const { return h; }

void Texture::Close() {
  if (gsglobal == nullptr) {
    return;
  }
  gsKit_TexManager_free(gsglobal, &texture);
  gsglobal = nullptr;
  texture = {};
}

void Texture::SetAlpha(float a) { this->alpha = a; }

Texture::~Texture() {
  Texture::Close();
  unregisterResource();
}

void Texture::registerResource() {
  if (!registered) {
    System::Shared()->AddResource(this);
    registered = true;
  }
}

void Texture::unregisterResource() {
  if (registered) {
    System::Shared()->RemoveResource(this);
    registered = false;
  }
}