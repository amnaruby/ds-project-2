#pragma once
#include "AppState.h"
namespace GUI::Map
{
inline constexpr Rectangle bounds{40, 154, 823, 358};
struct Palette
{
    Color grass{101, 145, 83, 255}, shade{88, 131, 73, 255}, blade{139, 171, 92, 255}, curb{188, 174, 137, 255},
        border{57, 65, 58, 255}, asphalt{70, 76, 82, 255}, stripe{225, 204, 139, 255}, shadow{23, 30, 34, 150},
        error{252, 139, 146, 255};
};
inline constexpr Palette colors{};
void load();
void unload();
void reset(int start = 0);
void accepted(Input input, int x, int phase, int edge);
void terrain();
void character();
bool ready();
int destination();
bool moving();
} // namespace GUI::Map
