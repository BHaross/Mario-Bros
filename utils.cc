#include "utils.hh"
#include "assert.hh"
using namespace std;

namespace pro2 {

void paint_hline(pro2::Window& window, int xini, int xfin, int y, Color color) {
    assert(xini <= xfin, "Els limits de la linia horitzontal no son valids.");
    for (int x = xini; x <= xfin; x++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_vline(pro2::Window& window, int x, int yini, int yfin, Color color) {
    assert(yini <= yfin, "Els limits de la linia vertical no son valids.");
    for (int y = yini; y <= yfin; y++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_rect(pro2::Window& window, Rect rect, Color color){
    assert(rect.top<=rect.bottom && rect.left<=rect.right, "Els límits del rectangle no són vàlids");
    for(int y_i = rect.top;y_i<=rect.bottom;y_i++){
        for(int x_i = rect.left;x_i<=rect.right;x_i++){
            window.set_pixel({x_i,y_i}, color);
        }
    }
}

void paint_sprite(pro2::Window&              window,
                  pro2::Pt                   orig,
                  const vector<vector<int>>& sprite,
                  bool                       mirror) {
    assert(!sprite.empty(), "L'sprite no pot ser buit.");
    for (int i = 0; i < sprite.size(); i++) {
        const vector<int>& line = sprite[i];
        for (int j = 0; j < line.size(); j++) {
            const int _j = mirror ? line.size() - j - 1 : j;
            if (line[_j] >= 0) {
                window.set_pixel({orig.x + j, orig.y + i}, line[_j]);
            }
        }
    }
}

}  // namespace pro2