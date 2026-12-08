#include <bn_core.h>
#include <bn_sprite_ptr.h>
#include <bn_sprite_animate_actions.h>

#include "bn_sprite_items_bnc_bubble.h"

#include "bnc/bnc_bubbles.h"
#include "bnc/bnc_squid.h"
#include "bnc/bnc_whale.h"
#include "bnc/bnc_squid_escape.h"
#include "mj/mj_game_data.h"


namespace bnc {

    //bubble constructor
    Bubbles::Bubbles(bn::fixed bubble_x, bn::fixed bubble_y, bn::fixed bubble_speed) :
    _bubble(bn::sprite_items::bnc_bubble.create_sprite(bubble_x, bubble_y)),
    _bubble_speed(bubble_speed)
    {}

    void Bubbles::update(){
        _bubble.set_y(_bubble.y() - _bubble_speed);

        if(_bubble.y() < MIN_Y){
            _bubble.set_y(MAX_Y);
        }
    }

    }
