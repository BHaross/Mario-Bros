#ifndef MONEDA_HH
#define MONEDA_HH

#include <vector>
#include "window.hh"
#include <iostream>
using namespace std;

class Coin {
  private:
    pro2::Pt pos_;
    bool collected_;
    static const vector<vector<vector<int>>> coin_sprites;
  public:
    Coin() : pos_({0,0}), collected_(false) {}
    Coin(const Coin& other) : pos_(other.pos_), collected_(other.collected_) {}
    Coin(int x, int y) : pos_({x,y}), collected_(false) {}

    void paint(pro2::Window& window, int currspr);
    void recollected(){
      collected_ = true;
    }
    bool has_collected_it(pro2::Pt pt);
};

#endif