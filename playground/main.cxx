#include "playground.h"


auto main() -> int {
    auto r = playground::run();
    return !!r ? 0:-1;
}
