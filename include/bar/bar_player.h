#pragma once

#include <bn_sprite_animate_actions.h>
#include <bn_sprite_ptr.h>
#include <bn_rect.h>
#include <bn_keypad.h>

#include "bar_coin.h"
#include "bar_create_bounding_box.h"

#include "bn_sprite_items_bar_ring.h"

// All game functions/classes/variables/constants scoped to the namespace
namespace bar
{
    class bar_player
    {

    public:
        /**
         * @param player_position_x where the player is spawned on the x axis. The character will be static.
         * @param player_position_y where the player is spawned on the y axis.
         */
        bar_player(bn::fixed player_postion_x, bn::fixed player_position_y, bn::size player_size);

        /**
         * Reads from the left bupper and triggers the left hitbox to collect coins.
         * @param coins a array of sprites to be collected.
         */
        void update_lower_left(bar_coin &coins);

        /**
         * Reads from the right bupper and triggers the right hitbox to collect coins.
         * @param coins a array of sprites to be collected.
         */
        void update_lower_right(bar_coin &coins);

        /**
         * Check whether player has hit the coins and
         * returns either true or false.
         */
        bool is_hit() const;

        /**
         * Sets the hit parameter to either true or false depending if the coin was hit when in the player's hitbox,
         */
        void set_hit(bool condition);

        /**
         * Plays through the player sprites animation frames.
         */
        void update_animation();

    private:
        // The sprite to display the player
        bn::sprite_ptr _sprite;
        // The sprites animations
        bn::sprite_animate_action<9> _player_animation;
        // The player sprites size
        bn::size _size;
        // The player's sprite hitboxes
        bn::rect _bounding_box;
        // Variable to check whether the player has hit the coin sprite
        bool _hit;
    };
}
