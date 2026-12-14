#include <cstdlib>
#include <ctime>

#include "app.h"
#include "raylib.h"


int main(void) {
  SetTraceLogLevel(LOG_ALL);
  std::srand(std::time(nullptr));

  App app{};
  app.init();
  app.run();
}
