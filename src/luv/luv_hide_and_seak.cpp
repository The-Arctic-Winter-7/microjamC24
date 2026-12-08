#include "luv_hide_and_seak.h"
#include "mj/mj_game_list.h"
#include "bn_regular_bg_items_luv_seafloor.h"
#include "luv/luv_methods.h"
#include "bn_sound_items.h"

// String arrays for the credits can go in an anonymous namespace
namespace
{
    constexpr bn::string_view code_credits[] = {"Corey Brown", "Russell Fisher"};
    constexpr bn::string_view graphics_credits[] = {"Corey Brown", "Russell Fisher"};
    constexpr bn::string_view sfx_credits[] = {"Spring Spring"};
    constexpr bn::string_view music_credits[] = {"Chongusbongus"};
}

// Macros used to add game to game list
MJ_GAME_LIST_ADD(luv::luv_hide_and_seak) // The class of the game is used here
MJ_GAME_LIST_ADD_CODE_CREDITS(code_credits)
MJ_GAME_LIST_ADD_GRAPHICS_CREDITS(graphics_credits)
MJ_GAME_LIST_ADD_MUSIC_CREDITS(music_credits)
MJ_GAME_LIST_ADD_SFX_CREDITS(sfx_credits)

namespace luv
{
    luv_hide_and_seak::luv_hide_and_seak([[maybe_unused]] int completed_games, [[maybe_unused]] const mj::game_data &data) : mj::game("luv"),
        _player(PLAYER_SPAWN, PLAYER_SPEED),
        _anemone({data.random.get_fixed(SEA_FLOOR_MIN_X, SEA_FLOOR_MAX_X),
        data.random.get_fixed(SEA_FLOOR_MIN_Y, SEA_FLOOR_MAX_Y)}),
        _background(bn::regular_bg_items::luv_seafloor.create_bg(0, 0)),
        timer()
    {
        play_sound(bn::sound_items::luv_bgm, completed_games, data);
        for (int i = 0; i < _recommended_trap_spawn(recommended_difficulty_level(completed_games, data)); i++)
        {
            _traps.push_back(luv_trap({data.random.get_fixed(MIN_X, MAX_X), data.random.get_fixed(TRAP_MIN_Y, TRAP_MAX_Y)}));
        }
        
    }

    bn::string<16> luv_hide_and_seak::title() const
    {
        return "Get Home!";
    }

    int luv_hide_and_seak::total_frames() const
    {
        return 300;
    }

    mj::game_result luv_hide_and_seak::play([[maybe_unused]] const mj::game_data &data)
    {
        bool lose = false;
        mj::game_result result(victory(), false);
        _player.update();
        _player._update_animation();
        _anemone._update_animation();
        
        for (luv_trap& _trap_single : _traps)
        {   /*Call the update animation function for each jellyfish */
            _trap_single.update_trap_animation(); 
            if(timer <= TRAP_UP) {
                _trap_single.float_up();
            } else if(timer > TRAP_UP){
                _trap_single.float_down();
            }

            if (_player.get_bounding_box().intersects(_trap_single.get_bounding_box()))
            {
                lose = true;
                return mj::game_result(lose, false);
            }
        }

        timer++;
        if (timer == MAX_TIMER)
        {
            timer = 0;
        }

        if(reached_safety(_player, _anemone)){
            bn::sound_items::luv_ding.play(1);
        }

        return result;
    };

    // Method to test if the player has beaten the minigame or not.
    bool luv_hide_and_seak::victory() const
    {
        return reached_safety(_player, _anemone);
    }

    int luv_hide_and_seak::_recommended_trap_spawn(mj::difficulty_level difficulty)
    {
        if (difficulty == mj::difficulty_level::EASY)
        {
            return 0;
        }
        else if (difficulty == mj::difficulty_level::NORMAL)
        {
            return 6;
        }
        return 10;
    }

    bool luv_hide_and_seak::reached_safety(luv_player player, luv_anemone anemone) const
    {
        
        return player.get_bounding_box().intersects(anemone.get_bounding_box());
    }

    void luv_hide_and_seak::fade_in([[maybe_unused]] const mj::game_data &data)
    {
    }

    void luv_hide_and_seak::fade_out([[maybe_unused]] const mj::game_data &data)
    {
    }

}
