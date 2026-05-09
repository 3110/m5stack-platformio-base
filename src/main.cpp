// clang-format off
#include <M5Unified.h>
// clang-format on

void setup(void)
{
    M5.begin();
    M5_LOGI("Hello, M5Stack!");
}

void loop(void)
{
    M5.update();
}