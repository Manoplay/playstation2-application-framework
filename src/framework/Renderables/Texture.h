//
// Created by Alessandro Mascolo on 01/07/24.
//

#ifndef PS2APP_TEXTURE_H
#define PS2APP_TEXTURE_H

#include "Closeable.h"
#include "Renderable.h"

enum TextureType { PNG, BMP, JPEG, RAW, TIFF };

class Texture : public Renderable, public Closeable {
public:
  Texture(GSGLOBAL *gsGlobal, const char *path, TextureType type, int x, int y);
  Texture();
  ~Texture() override;
  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  Texture(Texture &&other) noexcept;
  Texture &operator=(Texture &&other) noexcept;

  void Close() override;
  [[nodiscard]] unsigned int GetWidth() const;
  [[nodiscard]] unsigned int GetHeight() const;
  void SetAlpha(float a);
  void Move(int x, int y);
  void Render(GSGLOBAL *) override;

private:
  void registerResource();
  void unregisterResource();

  GSGLOBAL *gsglobal = nullptr;
  GSTEXTURE texture{};
  int x = 0;
  int y = 0;
  unsigned int w = 0;
  unsigned int h = 0;
  float alpha = 1.0f;
  bool registered = false;
  bool flipY = false;
};

#endif // PS2APP_TEXTURE_H
