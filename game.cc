#include "game.hh"
#include "assert.hh"
#include "utils.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150},Keys::Space,Keys::Left,Keys::Right),
      mario2_({(width+30)/ 2, 150},'W','A','D'),
      coins_{
        Coin((width+60)/2,150),
      },
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161),
      },
      finish_pause(true),
      frame_past(true),
      sprite_num(0),
      finished_(false) {
    assert(width > 0 && height > 0, "L'amplada i l'alcada del joc han de ser positives.");
    for (int i = 1; i < 20; i++) {
        platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150, 161));
    }
}

void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }
}

void Game::update_objects(pro2::Window& window) {
    mario_.update(window, platforms_,coins_);
    mario2_.update(window,platforms_,coins_);
}

void Game::pause(pro2::Window& window){
    if (window.is_key_down('P')) {
        if(finish_pause){
            finish_pause = false;
            return;
        }
        finish_pause = true;
        return;
    }
}

void Game::animate(pro2::Window& window){
    if(window.frame_count()%42==0){
        if(frame_past){
            frame_past=false;
        }else{
            frame_past=true;
        }
    }
    if(window.frame_count()%8==0){
        sprite_num++;
        if(sprite_num>=4){
            sprite_num=0;
        }
    }
}

void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();
    int dx = pos.x-cam.x, dy = pos.y-cam.y;
    window.move_camera({dx,dy});
}

void Game::update(pro2::Window& window) {
    animate(window);
    process_keys(window);
    pause(window);
    if(finish_pause){
        update_objects(window);
        update_camera(window);
    }
}

void Game::paint(pro2::Window& window) {
    window.clear(sky_blue);
    const Rect cam = window.camera_rect();
    const Rect rect = {cam.left+10,cam.top+10,cam.right-400,cam.bottom-240};
    if(frame_past){
        pro2::paint_rect(window,rect,yellow);
    }else{
        pro2::paint_rect(window,rect,sky_blue);
    }
    for (const Platform& p : platforms_) {
        p.paint(window);
    }
    for (Coin& c : coins_) {
        c.paint(window,sprite_num);
    }
    mario_.paint(window);
    mario2_.paint(window);
    pro2::paint_hline(window,cam.left,cam.right,cam.bottom-1,yellow);
    pro2::paint_hline(window,cam.left,cam.right,cam.top,yellow);
    pro2::paint_vline(window,cam.left,cam.top,cam.bottom,yellow);
    pro2::paint_vline(window,cam.right-1,cam.top,cam.bottom,yellow);
}