#pragma once

#include <bn_fixed_rect.h>
#include <bn_fixed_point.h>
#include <bn_sprite_ptr.h>
#include <bn_display.h>

#include <bn_sprite_animate_actions.h>

// Namespace used for the cia project
namespace cia
{
    /**
     * Values used for finding the sides of the gba screen
     */
    // right edge and left edge of the screen (0 is the middle)
    static constexpr int MAX_X = bn::display::width() / 2;
    static constexpr int MIN_X = -bn::display::width() / 2;
    // bottom edge and top edge of the screen
    static constexpr int MAX_Y = bn::display::height() / 2;
    static constexpr int MIN_Y = -bn::display::height() / 2;

    /**
     * The character of our main game. This represents the scuba guy
     */
    class player
    {
    public:
        /**
         * The constructor of the class. It takes a starting position and a set speed.
         *
         * @param starting_position The starting position of the player
         * @param speed The speed of the player. It's fixed
         */
        player(bn::fixed_point starting_position, bn::fixed speed);

        /**
         * Used to update the player every frame.
        */
        void update(); 

        /**
         * Returns a "box" of the player. Used for when checking if a specific entity overlaps with the player
         *
         * @return A bn::fixed_rect of the player
         */
        bn::fixed_rect rect() const;

        /**
         * Returns the x position of the player
         *
         * @return A bn::fixed of the x poisition of the player
         */
        bn::fixed get_x() const;

        /**
         * Returns the y position of the player
         *
         * @return A bn::fixed of the y poisition of the player
         */
        bn::fixed get_y() const;

    private:
        /**
         * Handles the player movement based on the users input on the d-pad
         */
        void _handle_player_movement();

        /**
         * Keeps the player from going out of the screen
         */
        void _stay_within_screen();

        // The player sprite
        bn::sprite_ptr _sprite;

        // the swimming animation (4 frames)
        bn::sprite_animate_action<4> _action;

        // The speed of the player
        bn::fixed _speed;
    };
}