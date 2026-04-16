#include "moneda.hh"
#include "assert.hh"
#include "utils.hh"
using namespace std;

using pro2::Color;

const int b = 0;
const int _ = -1;
const int y = 0xfcff00;
const int o = 0xFFD000;
const int w = 0xFFFFFF;

const vector<vector<vector<int>>> Coin::coin_sprites{
  {
    {_,_,_,_,b,b,b,b,_,_,_,_},
    {_,_,b,b,w,w,w,w,b,b,_,_},
    {_,b,w,w,y,y,y,y,y,o,b,_},
    {_,b,w,o,y,w,w,y,y,o,b,_},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {b,w,o,y,w,y,y,b,y,y,o,b},
    {_,b,o,y,y,b,b,y,y,o,b,_},
    {_,b,o,o,y,y,y,y,o,o,b,_},
    {_,_,b,b,o,o,o,o,b,b,_,_},
    {_,_,_,_,b,b,b,b,_,_,_,_},

  },{
    {_,_,_,_,_,b,b,_,_,_,_,_},
    {_,_,_,_,b,w,w,b,_,_,_,_},
    {_,_,_,b,w,o,o,o,b,_,_,_},
    {_,_,_,b,w,y,y,o,b,_,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,b,w,o,w,b,y,o,b,_,_},
    {_,_,_,b,o,y,y,o,b,_,_,_},
    {_,_,_,b,o,o,o,o,b,_,_,_},
    {_,_,_,_,b,o,o,b,_,_,_,_},
    {_,_,_,_,_,b,b,_,_,_,_,_},
  },{
    {_,_,_,_,_,b,b,_,_,_,_,_},
    {_,_,_,_,b,w,w,b,_,_,_,_},
    {_,_,_,_,b,o,o,b,_,_,_,_},
    {_,_,_,_,b,y,y,b,_,_,_,_},
    {_,_,_,b,y,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,b,w,y,o,o,b,_,_,_},
    {_,_,_,_,b,y,y,b,_,_,_,_},
    {_,_,_,_,b,o,o,b,_,_,_,_},
    {_,_,_,_,b,o,o,b,_,_,_,_},
    {_,_,_,_,_,b,b,_,_,_,_,_},
  },{
    {_,_,_,_,_,b,b,_,_,_,_,_},
    {_,_,_,_,b,w,w,b,_,_,_,_},
    {_,_,_,b,w,y,w,o,b,_,_,_},
    {_,_,_,b,w,w,y,y,b,_,_,_},
    {_,_,b,w,w,y,w,y,y,b,_,_},
    {_,_,b,w,y,w,y,w,y,b,_,_},
    {_,_,b,w,w,y,w,y,y,b,_,_},
    {_,_,b,w,y,w,y,w,y,b,_,_},
    {_,_,b,w,w,y,w,y,y,b,_,_},
    {_,_,b,w,y,w,y,w,y,b,_,_},
    {_,_,b,w,w,y,w,y,y,b,_,_},
    {_,_,b,w,y,w,y,w,y,b,_,_},
    {_,_,_,b,w,y,w,y,b,_,_,_},
    {_,_,_,b,y,w,y,y,b,_,_,_},
    {_,_,_,_,b,y,y,b,_,_,_,_},
    {_,_,_,_,_,b,b,_,_,_,_,_},
  }
};

void Coin::paint(pro2::Window&window, int currspr){
  if(!collected_){
    paint_sprite(window, {pos_.x-6,pos_.y-15}, coin_sprites[currspr], false);
  }
}

bool Coin::has_collected_it(pro2::Pt pt){
  if(!collected_){
    return pos_.x-6 <= pt.x && pt.x <= pos_.x+6 && pos_.y-15 <= pt.y && pt.y <= pos_.y+15;
  }else{
    return false;
  }
}