#include <bn_string_view.h>
#include <bn_string.h>

#include "ugb/ugb_entity_manager.h"
#include "ugb/ugb_fish_food.h"

#include "mj/mj_game_list.h"
#include "mj/mj_game.h"

#include "bn_sound_items.h"
#include "bn_regular_bg_items_ugb_background.h"

// String arrays for the credits can go in an anonymous namespace
namespace
{
    constexpr bn::string_view code_credits[] = { "Nick B and Colin R" };
    constexpr bn::string_view graphics_credits[] = { "Nick B and Colin R" };
    constexpr bn::string_view sfx_credits[] = {"Spring Spring"};
    constexpr bn::string_view music_credits[] = {"congusbongus"};
}

    // Macros used to add game to game list
    MJ_GAME_LIST_ADD(ugb::ugb_fish_food)
    MJ_GAME_LIST_ADD_CODE_CREDITS(code_credits)
    MJ_GAME_LIST_ADD_GRAPHICS_CREDITS(graphics_credits)
    MJ_GAME_LIST_ADD_MUSIC_CREDITS(music_credits)
    MJ_GAME_LIST_ADD_SFX_CREDITS(sfx_credits)

namespace ugb {
    ugb_fish_food::ugb_fish_food([[maybe_unused]] int completed_games, [[maybe_unused]] const mj::game_data& data) : 
    mj::game("ugb"), _player(constants::player::INITIAL_X, constants::player::INITIAL_Y, constants::player::SPEED), 
    _background(bn::regular_bg_items::ugb_background.create_bg(0, 0)) 

    {
        // Get recommended difficulty level
        mj::difficulty_level difficulty = recommended_difficulty_level(completed_games, data);

        // Convert it to an int for array indexing
        int difficulty_ind = static_cast<int>(difficulty);

        // Tune some things for this difficulty level
        _state.required_score = constants::difficulty::REQUIRED_SCORE[difficulty_ind];
        _state.hook_count = constants::difficulty::HOOK_SPAWNS[difficulty_ind];

        // Initialize score
        update_score(data.text_generator);

        //play sound
        play_sound(bn::sound_items::ugb_cunning, completed_games, data);

        // Spawn food
        bn::fixed_point spawn_location;
        int remaining = _state.required_score; // Amount of food to spawn in total
        int per_quadrant = (remaining + 3) / 4; // Amount of food that should spawn per quadrant (rounded up)
        int to_spawn = 0; // Amount of food to spawn in this quadrant
        // TODO: move most of this to a function?
        for (int quadrant = 0; quadrant < 4; quadrant++) {
            if (remaining == 0) {
                break;
            } else if (remaining < per_quadrant) { // Spawn the remaining food in this quadrant
                to_spawn = remaining;
            } else {
                to_spawn = per_quadrant;
            }
            for (int spawned = 1; spawned <= to_spawn; spawned++) {
                remaining--;
                spawn_location = get_safe_spawn_loc(data.random, _state, constants::spawn::SCREEN_QUADRANTS[quadrant][0], constants::spawn::SCREEN_QUADRANTS[quadrant][1]);
                if (spawn_location.x() == constants::MAX_X) {
                    continue; // Couldn't find a safe location
                }
                _state.food.emplace_back(spawn_location);
            }
        }

        // Spawn hooks
        remaining = _state.hook_count;
        per_quadrant = (remaining + 3) / 4;
        to_spawn = 0;
        for (int quadrant = 0; quadrant < 4; quadrant++) {
            if (remaining == 0) {
                break;
            } else if (remaining < per_quadrant) {
                to_spawn = remaining;
            } else {
                to_spawn = per_quadrant;
            }
            for (int spawned = 1; spawned <= to_spawn; spawned++) {
                remaining--;
                spawn_location = get_safe_spawn_loc(data.random, _state, constants::spawn::SCREEN_QUADRANTS[quadrant][0], constants::spawn::SCREEN_QUADRANTS[quadrant][1]);
                if (spawn_location.x() == constants::MAX_X) {
                    continue; // Couldn't find a safe location
                }
                _state.hooks.emplace_back(spawn_location, constants::difficulty::HOOK_SPEED[difficulty_ind]);
            }
        }
    }

    void ugb_fish_food::update_score(const bn::sprite_text_generator& text_generator) {
        _state.score_sprites.clear();
        bn::string<constants::MAX_SCORE_CHARS> score_string = bn::to_string<constants::MAX_SCORE_CHARS>(_state.score);
        text_generator.generate(constants::score::SCORE_X, constants::score::SCORE_Y, score_string, _state.score_sprites);
    }

    bn::string<16> ugb_fish_food::title() const {
        return "Eat little fish";
    }

    int ugb_fish_food::total_frames() const {
        return 600; // 10 seconds
    }

    bool ugb_fish_food::victory() const {
        if (_state.hit_hook) {
            return false;
        }
        if (_state.score >= _state.required_score) {
            return true;
        }
        return false;
    }

    mj::game_result ugb_fish_food::play([[maybe_unused]] const mj::game_data& data) {

        //GAME LOOP STUFF
        _player.update();
        
        bn::rect player_bounding_box = _player.bounding_box();

        for (Hook& hook : _state.hooks) {
            hook.update();

            if (player_bounding_box.intersects(hook.bounding_box())) {
                _state.hit_hook = true;
                return mj::game_result(true, false);
            }
        }

        //do an update for each food
        for (Food& food : _state.food) {
            food.update();
        }

        int points = _state.food_manager.collect_food(_state.food, player_bounding_box);

        if (points > 0) {
            _state.score += points;
            update_score(data.text_generator);
        }
        
        //end
        mj::game_result result(victory(), false);
        return result;
    }

    void ugb_fish_food::fade_in([[maybe_unused]] const mj::game_data &data) {

    }

    void ugb_fish_food::fade_out([[maybe_unused]] const mj::game_data &data) {

    }

}