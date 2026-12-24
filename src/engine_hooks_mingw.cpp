#include "engine_hooks.h"

// The CarPlay build does not install game-code hooks (the mod's own UI is replaced through texture
// bindings), and the MSVC SEH code in engine_hooks.cpp cannot be compiled by MinGW. Keep the same
// interface so that the watchdog code links; none of these functions change the game.
namespace ep {

bool EngineHooksInstall(const char*, bool) { return false; }
void EngineHooksDisable() {}
void EngineDisableGameGps() {}
void EngineRestoreGameGps() {}
void EngineSetObserveOnly(bool) {}
int EngineRedirects() { return 0; }
int EngineGpsSightings() { return 0; }
bool EngineRedirectRecent(unsigned) { return false; }

}  // namespace ep
