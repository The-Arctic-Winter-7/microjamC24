#pragma once

#include <bn_vector.h>
#include <bn_regular_bg_ptr.h>
#include <bn_sprite_animate_actions.h>


#include "mj_game.h"
#include "bar_player.h"
#include "bar_coin.h"
#include "bar_create_bounding_box.h"
#include "bar_spawn_coin.h"
#include "bar_constants.h"
#include "bn_sprite_items_bar_kraken.h"
#include "bn_sprite_items_bar_lb.h"
#include "bn_sprite_items_bar_rb.h"
#include "bn_regular_bg_items_bar_ocean.h"
#include "bn_sound_items.h"



// All game functionality, classes, fields
namespace bar
{
    class bar_snap_em_up : public mj::game
    {
    public:
        bar_snap_em_up(int complete_games, const mj::game_data &data);

        bn::string<16> title() const override;

        int total_frames() const override;

        mj::game_result play(const mj::game_data &data) override;

        bool victory() const override;

        void fade_in(const mj::game_data &data) override;

        void fade_out(const mj::game_data &data) override;

    private:
        bn::vector<bar_player, 2> _player_arms;
        bn::vector<bar_coin, MAX_COINS> _coins;
        bn::regular_bg_ptr _background;
        bn::sprite_ptr _kraken;
        bn::sprite_ptr _lb;
        bn::sprite_ptr _rb;
        bn::random &_rng;
        bn::sprite_animate_action<5> _kraken_animation;
        int _coin_hit_count;
        bool _coin_target_reached;
        int _game_timer;
        int _animation_timer;
        int _completed_games_global;

        bn::fixed _recommended_coin_speed(mj::difficulty_level difficulty);
        bn::fixed _recommended_spawn_speed(mj::difficulty_level difficulty);
        int _recommended_target_count(mj::difficulty_level difficulty);
    };
}