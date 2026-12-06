#pragma once
#include "AppState.h"
namespace GUI::Map
{
inline constexpr Rectangle bounds{40, 154, 823, 358};
struct Palette
{
    Color grass{101, 145, 83, 255}, shade{88, 131, 73, 255}, blade{139, 171, 92, 255}, curb{188, 174, 137, 255},
        border{57, 65, 58, 255}, asphalt{70, 76, 82, 255}, stripe{225, 204, 139, 255}, shadow{23, 30, 34, 150},
        pine{37, 83, 62, 255}, leaf{59, 110, 66, 255}, sun{155, 192, 86, 255}, brick{172, 81, 62, 255},
        roof{223, 128, 80, 255}, wall{244, 211, 155, 255}, ink{25, 20, 32, 255}, shirt{238, 233, 222, 255},
        skin{203, 141, 111, 255}, denim{48, 49, 74, 255};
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
