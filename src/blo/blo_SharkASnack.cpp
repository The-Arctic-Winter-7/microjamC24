#include "blo_SharkASnack.h"
#include "mj/mj_game_list.h"
#include "bn_sound_items.h"
#include "bn_regular_bg_items_blo_ocean_bg.h"

namespace
{
    constexpr bn::string_view code_credits[] = {"Brandon Mitzel", "Logan Highley"};
    constexpr bn::string_view graphics_credits[] = {"Brandon Mitzel", "Logan Highley"};
    constexpr bn::string_view sfx_credits[] = {"Brandon Mitzel"};
    constexpr bn::string_view music_credits[] = {"Joth"};

    // Places the shark can appear (keep them away from the player at {28, -10})
    constexpr bn::fixed_point shark_spots[] = {{-10, 20}, {-30, 30}, {-20, 40}, {10, 50}};
    constexpr int spot_count = sizeof(shark_spots) / sizeof(shark_spots[0]);
}

// Macros to add game to game list
MJ_GAME_LIST_ADD(blo::blo_SharkASnack)
MJ_GAME_LIST_ADD_CODE_CREDITS(code_credits)
MJ_GAME_LIST_ADD_GRAPHICS_CREDITS(graphics_credits)
MJ_GAME_LIST_ADD_MUSIC_CREDITS(music_credits)
MJ_GAME_LIST_ADD_SFX_CREDITS(sfx_credits)

namespace blo
{
    blo_SharkASnack::blo_SharkASnack(int completed_games, const mj::game_data &data) : mj::game("blo"),
                                                                                       _player(player({28, -10})),
                                                                                       _shark(_make_shark(recommended_difficulty_level(completed_games, data), data)),
                                                                                       _background(bn::regular_bg_items::blo_ocean_bg.create_bg())
    {
        // Play background music
        play_sound(bn::sound_items::blo_music, completed_games, data);
    }

    bn::string<16> blo_SharkASnack::title() const
    {
        return "Guard your snack";
    }

    int blo_SharkASnack::_window_for(mj::difficulty_level difficulty)
    {
        if (difficulty == mj::difficulty_level::HARD)
        {
            return 20; // 0.33 seconds
        }
        else if (difficulty == mj::difficulty_level::NORMAL)
        {
            return 31; // 0.52 seconds
        }
        else // Easy difficulty
        {
            return 51; // 0.85 seconds
        }
    }

    int blo_SharkASnack::_fakeout_count_for(mj::difficulty_level difficulty, const mj::game_data &data)
    {
        if (difficulty == mj::difficulty_level::HARD)
        {
            return 1 + data.random.get_int(shark::max_fakeouts); // 1 to 3
        }
        else if (difficulty == mj::difficulty_level::NORMAL)
        {
            return data.random.get_int(3) == 0 ? 2 : 1; // 1, with a 1 in 3 chance of 2
        }

        return 0; // Easy
    }

    bool blo_SharkASnack::_seal_fakeout(mj::difficulty_level difficulty, const mj::game_data &data)
    {
        // 50% chance for a seal round to occur on hard difficulty
        return difficulty == mj::difficulty_level::HARD && data.random.get_int(2) == 0;
    }

    shark blo_SharkASnack::_make_shark(mj::difficulty_level difficulty, const mj::game_data &data)
    {
        // Pick a starting spot, then a different spot after each fakeout
        int spot = data.random.get_int(spot_count);
        bn::fixed_point starting_position = shark_spots[spot];

        bn::array<bn::fixed_point, shark::max_fakeouts> fakeout_positions;
        for (int i = 0; i < shark::max_fakeouts; ++i)
        {
            spot = (spot + 1 + data.random.get_int(spot_count - 1)) % spot_count;
            fakeout_positions[i] = shark_spots[spot];
        }

        return shark(starting_position,
                     fakeout_positions,
                     _window_for(difficulty),
                     _fakeout_count_for(difficulty, data),
                     _seal_fakeout(difficulty, data));
    }

    int blo_SharkASnack::total_frames() const
    {
        return 600; // 10 seconds
    }

    mj::game_result blo_SharkASnack::play([[maybe_unused]] const mj::game_data &data)
    {
        if (lose())
        {
            // The snack was stolen: freeze the shark and let the losing animation play
            _lose_timer++;
            _player.play_lose(_shark.bonked_seal());
            return mj::game_result(_lose_timer >= lose_length, false);
        }

        _player.update(_shark);
        _shark.update();

        // The game ends right away on a win, and after the animation on a loss
        return mj::game_result(victory(), false);
    }

    bool blo_SharkASnack::victory() const
    {
        return _shark.bonked() || _shark.seal_survived();
    }

    bool blo_SharkASnack::lose() const
    {
        return _shark.snack_stolen();
    }

    void blo_SharkASnack::fade_in([[maybe_unused]] const mj::game_data &data)
    {
    }

    void blo_SharkASnack::fade_out([[maybe_unused]] const mj::game_data &data)
    {
    }
}
