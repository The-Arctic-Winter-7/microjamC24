#pragma once

#include <bn_fixed_point.h>
#include <bn_sprite_ptr.h>
#include <bn_sprite_animate_actions.h>
#include <bn_display.h>
#include <bn_rect.h>

// All game functions/classes/variables/constants scoped to the namespace
namespace mck {

/**
 * A character controlled with the d-pad.
 */
class player {

    public:
        /**
         * player constructor
         * 
         * @param starting_position the location to start the player at
         * @param speed the pixels/frame the player moves at in each dimension
         */
        player(bn::fixed_point starting_position, bn::fixed speed);

        bn::rect hitbox() const;

        /**
         * Reads from the d-pad and moves the player by one frame accordingly.
         */
        void update();
    
    private:
        // The sprite to display the player
        bn::sprite_ptr _sprite;
        // The pixels/frame the player moves in each dimension
        bn::fixed _speed;

        bn::sprite_animate_action<2> _animation;

        /**
         * Reads from the d-pad and moves the player by one frame accordingly.
         */
        void _update_position();

        void _fish_animation();

        void _player_sound_effect();
        
};

}
