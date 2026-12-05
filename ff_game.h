// ff_game.h - resolve class/ham cua Free Fire bang ten luc runtime + ESP + aim
#pragma once
#include "ff_il2cpp.h"

namespace ff {

struct Entity {
    float head[3];      // world
    float feet[3];      // world
    float sx, sy;       // screen dau, goc trai-tren (pixel game)
    float fsx, fsy;     // screen chan
    float dist;
    int   team;
    int   hp;
    bool  dead, visible, onscreen;
    char  name[40];
};

struct Settings {
    bool  esp         = true;
    bool  box         = true;
    bool  name        = true;
    bool  dist        = true;
    bool  aim         = false;
    bool  skipTeam    = true;    // bo qua dong doi
    bool  onlyVisible = false;
    float fovPx       = 260.f;   // ban kinh FOV (pixel man hinh)
    float smooth      = 0.28f;   // 1.0 = giat ngay, 0.1 = rat muot
    int   teamLocal   = -1;
};

Settings& settings();

// bind il2cpp + resolve class (goi sau khi il2cpp init xong)
bool boot();
bool resolved();

// kich thuoc man hinh game (pixel), overlay dung de doi toa do
int screen_w();
int screen_h();

// chup danh sach player
int  snapshot(Entity* out, int maxEntities);
// 1 nhip aim (chon target gan tam nhat trong FOV)
void aim_step(const Entity* list, int n);

void worker_start();
void worker_stop();

// ghi class + field offset + method cua 1 namespace ra file (lay offset tinh cho build nay)
bool dump_namespace(const char* ns, const char* path);

} // namespace ff
