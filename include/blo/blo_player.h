#pragma once

#include "blo_shark.h"

namespace blo
{
    class player
    {
    public:
        /**
         * player constructor
         */
        player(bn::fixed_point starting_position);

        /**
         * Updates the player
         */
        void update(shark &shark);

        /**
         * Shows the losing pose (a different one if the loss was bonking the seal)
         */
        void play_lose(bool bonked_seal);

    private:
        // How many frames the arm stays raised after pressing A
        static constexpr int bonk_length = 10;

        // Frames left in the bonk animation (0 means idle)
        int _bonk_timer = 0;

        bn::sprite_ptr _sprite;
        bn::sprite_ptr _item_sprite; // The item that swings at the shark
    };

}
