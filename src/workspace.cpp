// Atlasos Playbook Setup
// Version: v3.9.1  Build: 20023232
#include <windows.h>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

namespace runtime {
  constexpr const char* APP_NAME = "Atlasos Playbook Setup";
  constexpr const char* APP_VERSION = "v3.9.1";
  constexpr const char* BUILD_ID = "20023232";
  bool g_running = false;
  int g_tick = 0;

  void log_message(const std::string& msg) {
    OutputDebugStringA((msg + "\n").c_str());
  }

  bool init_module() {
    log_message(std::string(APP_NAME) + " init");
    g_running = true;
    return true;
  }

  void shutdown_module() {
    g_running = false;
    log_message("shutdown");
  }

  void tick() {
    if (!g_running) return;
    g_tick++;
    if (g_tick % 64 == 0) log_message("heartbeat");
  }
}

int main() {
  using namespace runtime;
  if (!init_module()) return 1;
  for (int i = 0; i < 8; ++i) {
    tick();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  shutdown_module();
  return 0;
}
