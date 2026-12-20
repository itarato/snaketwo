#include <cstdlib>
#include <ctime>

#include "app.h"
#include "raylib.h"

int main(int argc, char *argv[]) {
  SetTraceLogLevel(LOG_ALL);
  std::srand(std::time(nullptr));

  LOG("ARGC: %d", argc);
  int start_level{0};
  if (argc == 2) {
    start_level = atoi(argv[1]);
  }

  App app{};
  app.init(start_level);
  app.run();
}
