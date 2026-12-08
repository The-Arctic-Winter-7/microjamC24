#pragma once

#include <bn_fixed_point.h>
#include <bn_random.h>

#include "ugb/ugb_game_state.h"

namespace ugb {


    bool _check_if_safe(bn::fixed spawn_x, bn::fixed spawn_y, Entity& entity);

    /**
    * Returns a safe spawn location if available or bn::fixed_point(constants::MAX_X, 0) if one can't be found.
    * 
    * @param random A bn::random RNG (preferably from mj::game_data)
    * @param state A ugb::GameState
    * @param x_range Horizontal bounds for the returned location
    * @param y_range Vertical bounds for the returned location
    */
    bn::fixed_point get_safe_spawn_loc(bn::random& random, GameState& state, const int(&x_range)[2], const int(&y_range)[2]);

    /**
    * Returns a safe spawn location if available or bn::fixed_point(constants::MAX_X, 0) if one can't be found.
    * If one is found, the returned location will fall between constants::spawn::MIN_X and constants::spawn::MAX_X (and _Y).
    * 
    * @param random A bn::random RNG (preferably from mj::game_data)
    * @param state A ugb::GameState
    */
    bn::fixed_point get_safe_spawn_loc(bn::random& random, GameState& state);

}