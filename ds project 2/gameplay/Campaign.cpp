#include "Campaign.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
using namespace std;
namespace fs = std::filesystem;
fs::path Campaign::location()
{
    wchar_t *app = nullptr;
    size_t n = 0;
    _wdupenv_s(&app, &n, L"LOCALAPPDATA");
    fs::path p = app ? fs::path(app) : fs::path();
    free(app);
    return p.is_absolute() ? p / "VaultHeist2" / "campaign.txt" : fs::path();
}
bool Campaign::load(const fs::path &file)
{
    best = {};
    ifstream in(file);
    string header;
    array<int, 10> values{};
    if (!(in >> header) || header != "VH2")
        return false;
    bool gap = false;
    for (int &v : values)
    {
        if (!(in >> v) || v < 0 || v > 3 || (gap && v))
            return false;
        gap = v == 0;
    }
    if (in >> header)
        return false;
    best = values;
    return true;
}
bool Campaign::award(int i, int stars, const fs::path &file)
{
    if (!unlocked(i) || stars < 1 || stars > 3)
        return false;
    best[i] = max(best[i], stars);
    if (file.empty())
        return false;
    error_code ec;
    fs::create_directories(file.parent_path(), ec);
    if (ec)
        return false;
    auto temp = file;
    temp += ".tmp";
    ofstream out(temp);
    out << "VH2";
    for (int b : best)
        out << " " << b;
    out << "\n";
    out.close();
    if (!out)
        return false;
    fs::rename(temp, file, ec);
    return !ec;
}
