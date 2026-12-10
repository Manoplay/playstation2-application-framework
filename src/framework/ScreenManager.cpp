//
// Created by Alessandro Mascolo on 26/05/24.
//

#include "ScreenManager.h"
#include "Renderables/Color.h"
#include "System.h"
#include <dmaKit.h>
#include <timer.h>

ScreenManager::ScreenManager() {
  System::Shared()->AddResource(this);

  currentScreen = nullptr;

  gsGlobal = gsKit_init_global();
  gsFontM = gsKit_init_fontm();
  dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
              D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);

  gsGlobal->PSM = GS_PSM_CT32;
  gsGlobal->PSMZ = GS_PSMZ_16S;
  gsGlobal->ZBuffering = GS_SETTING_ON;

  // Initialize the DMAC
  dmaKit_chan_init(DMA_CHANNEL_GIF);

  gsGlobal->PrimAlphaEnable = GS_SETTING_ON;

  gsKit_init_screen(gsGlobal);
  gsKit_fontm_upload(gsGlobal, gsFontM);
  gsFontM->Spacing = 0.95f;

  gsKit_mode_switch(gsGlobal, GS_ONESHOT);

  gsKit_set_clamp(gsGlobal, GS_CMODE_CLAMP);
  gsKit_set_test(gsGlobal, GS_ZTEST_OFF);
}

[[noreturn]] void ScreenManager::Main() {
  if (currentScreen == nullptr) {
    while (true) {
      gsKit_clear(gsGlobal, Colors::Red);
      gsKit_queue_exec(gsGlobal);
      gsKit_sync_flip(gsGlobal);
    }
    // TODO: In the future, we should migrate to a structured Error Screen.
  }
  StartTimerSystemTime();
  u64 lastTime = GetTimerSystemTime();

  while (true) {
    const u64 now = GetTimerSystemTime();
    const float dt =
        static_cast<float>(now - lastTime) / static_cast<float>(kBUSCLK);
    lastTime = now;

    currentScreen->PreUpdate();
    gsKit_clear(gsGlobal, currentScreen->GetBackgroundColor());
    currentScreen->Render(gsGlobal);
    gsKit_queue_exec(gsGlobal);
    gsKit_sync_flip(gsGlobal);
    gsKit_TexManager_nextFrame(gsGlobal);
    currentScreen->Update(dt);
  }
}

void ScreenManager::SwitchScreen(Screen *screen) { currentScreen = screen; }

GSGLOBAL *ScreenManager::GetGSGLobal() const { return gsGlobal; }

FontM ScreenManager::EmitFontMRenderable(const char *text, int x, int y) {
  return {gsFontM, x, y, text};
}

Texture ScreenManager::EmitTextureRenderable(const std::string &path, int x,
                                             int y) {
  std::string extension =
      path.length() > 3 ? path.substr(path.length() - 3) : path;
  TextureType type = RAW;
  if (extension == "jpg")
    type = JPEG;
  else if (extension == "png")
    type = PNG;
  else if (extension == "bmp")
    type = BMP;
  else if (extension == "iff")
    type = TIFF;
  return {gsGlobal, path.c_str(), type, x, y};
}

void ScreenManager::Close() {
  gsKit_free_fontm(gsGlobal, gsFontM);
  gsKit_vram_clear(gsGlobal);
  gsKit_deinit_global(gsGlobal);
}
