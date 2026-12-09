#pragma once

#include "mj/mj_game.h"
#include <bn_regular_bg_ptr.h>
#include <bn_sprite_ptr.h>

#include "blo/blo_player.h"
#include "blo/blo_shark.h"

namespace blo
{
    class blo_SharkASnack : public mj::game
    {
    public:
        /**
         * Constructor for an instance of SharkASnack
         *
         * @param completed_games how many microgames the player has completed so far
         * @param data shared information, such as a rng and number of frames left in the microgame
         */
        blo_SharkASnack(int completed_games, const mj::game_data &data);

        /**
         * The instructions given to the player at the beginning of the microgame.
         *
         * Must be <= 16 characters long
         */
        bn::string<16> title() const override;

        /**
         * How long the timer for the game should be set to in frames.
         *
         * 60 frames is approx 1 second
         */
        int total_frames() const override;

        /**
         * play is repeatedly called while the microgame is playing.
         *
         * @param data shared information, such as a rng and number of frames left in the microgame
         * @return the mj::game result indicating whether the game has finished and whether the title should be hidden
         */
        mj::game_result play(const mj::game_data &data) override;

        /**
         * Returns whether the player has won the microgame.
         *
         */
        bool victory() const override;

        /**
         * Returns whether the player has lost the microgame.
         */
        bool lose() const;

        /**
         * Called repeatedly as the game fades into view.
         *
         * @param data shared information, such as a rng and number of frames left in the microgame
         */
        void fade_in(const mj::game_data &data) override;

        /**
         * Called repeatedly as the game fades out of view.
         *
         * @param data shared information, such as a rng and number of frames left in the microgame
         */
        void fade_out(const mj::game_data &data) override;

    private:
        // How many frames the losing animation plays before the game ends
        static constexpr int lose_length = 60;

        // Frames since the snack was stolen
        int _lose_timer = 0;

        // Builds the shark for the given difficulty
        static shark _make_shark(mj::difficulty_level difficulty, const mj::game_data &data);

        // Hit window in frames for the given difficulty
        static int _window_for(mj::difficulty_level difficulty);

        // How many times the shark fakes out (more on harder difficulties)
        static int _fakeout_count_for(mj::difficulty_level difficulty, const mj::game_data &data);

        // Whether this round is a seal round (hard difficulty only, 50% chance)
        static bool _seal_fakeout(mj::difficulty_level difficulty, const mj::game_data &data);

        player _player;
        shark _shark;
        bn::regular_bg_ptr _background;
    };
}