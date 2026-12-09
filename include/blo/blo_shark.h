#pragma once

#include <bn_sprite_animate_actions.h>

#include <bn_fixed_point.h>
#include <bn_sprite_ptr.h>
#include <bn_sprite_item.h>
#include <bn_array.h>

namespace blo
{
    class shark
    {
    public:
        // The most fakeouts one round can have
        static constexpr int max_fakeouts = 3;

        /**
         * shark constructor
         *
         * @param starting_position the location of the shark
         * @param fakeout_positions where the shark resurfaces after each fakeout, in order
         * @param window the timing window
         * @param fakeout_count how many times the shark fakes out (0 to max_fakeouts)
         * @param has_seal_fakeout if the seal (false enemy) will fakeout
         */
        shark(bn::fixed_point starting_position, const bn::array<bn::fixed_point, max_fakeouts> &fakeout_positions, int window, int fakeout_count, bool has_seal_fakeout);

        void update();

        // Hits the shark
        void bonk();

        // Checks to see if the shark has been hit
        bool bonked() const;

        // Checks to see if the shark stole the snack
        bool snack_stolen() const;

        // Checks to see if the seal survived after emerging
        bool seal_survived() const;

        // Checks to see if the player lost by bonking the seal
        bool bonked_seal() const;

        // Checks to see if the shark is fully emerged (Ready to hit)
        bool is_emerged() const;

        // Where the shark (or seal) is on screen
        bn::fixed_point position() const;

        // Checks to see if the seal (false enemy) is doing a fakeout
        bool is_seal_fakeout() const;

    private:
        // The stages the shark (or seal) goes through each round
        enum class stage
        {
            submerged, // Hidden underwater
            peeking,   // First frame, half emerged
            rising,    // Second frame
            emerged,   // Third frame, ready to be hit
            seal       // Seal round, shark stays hidden
        };

        // How many frames each emerge stage lasts
        static constexpr int frames_per_stage = 30;

        // How many frames each emerge stage lasts after a fakeout (faster than the first time)
        static constexpr int fast_frames_per_stage = 20;

        // How many frames are in the A button animation
        static constexpr int prompt_frame_count = 2;

        // How many game frames each animation frame lasts
        static constexpr int prompt_frame_length = 5;

        // Shows the shark sprite frame that matches the current emerge stage
        void _update_sprite();

        // Plays the sound for the current emerge stage when the stage changes
        void _play_stage_sound();

        // Shows the "press A" prompt above the shark while it can be hit
        void _update_prompt();

        // Runs one frame of a seal round (hard difficulty only)
        void _update_seal_round(int frames_since_emerge);

        // Runs one frame of a normal shark round
        void _update_shark_round(int frames_since_emerge);

        bn::sprite_ptr _sprite;
        bn::sprite_ptr _seal_sprite;
        bn::sprite_animate_action<3> _seal_animation; // Three frames
        bn::sprite_ptr _prompt_sprite;
        bn::array<bn::fixed_point, max_fakeouts> _fakeout_positions;
        int _emerge_start = 180;
        int _window;
        int _fakeout_count;
        bool _has_seal_fakeout;
        int _fakeout_length = 15;
        bool _snack_stolen = false;
        bool _seal_survived = false;
        bool _bonked = false;
        bool _bonked_seal = false;
        int _frames = 0;
        stage _emerge_stage = stage::submerged;
        stage _last_emerge_stage = stage::submerged;
        int _prompt_timer = 0;
    };
}