//
// Created by Alessandro Mascolo on 19/08/24.
//

#include "System.h"
#include <algorithm>
#include <libpwroff.h>
#include <loadfile.h>
#include <sifrpc.h>
#include <cstdio>

System *System::instance = nullptr;

System *System::Shared() {
  if (instance == nullptr) {
    instance = new System();
  }
  return instance;
}

void System::Shutdown() {
  SifInitRpc(0);
  SifLoadFileInit();
  if (int result; (result = SifLoadModule("host:poweroff.irx", 0, nullptr)) < 0) {
    printf("Could not load \"host:poweroff.irx\": %d\n", result);
    return;
  }
  poweroffInit();
  for (const auto &closeable : instance->closeables) {
    closeable->Close();
  }
  poweroffShutdown();
}

void System::AddResource(Closeable *closeable) {
  if (closeable != nullptr) {
    closeables.push_back(closeable);
  }
}

void System::RemoveResource(Closeable *closeable) {
  closeables.erase(std::remove(closeables.begin(), closeables.end(), closeable),
                   closeables.end());
}