#include "dna_get_hooked.h"
#include "dna_player.h"

#include "mj/mj_game_list.h"
#include "bn_regular_bg_items_dna_background.h"

#include "bn_sound_items.h"

namespace
{
    constexpr bn::string_view code_credits[] = { "Kealii Ohumukini", "Angela Brown" };
    constexpr bn::string_view graphics_credits[] = { "Kealii Ohumukini", "Angela Brown" };
    constexpr bn::string_view sfx_credits[] = {"artisticdude"};
    constexpr bn::string_view music_credits[] = {"SpiderDave"};

    bn::fixed enemy_speed(mj::difficulty_level difficulty) {
        if (difficulty == mj::difficulty_level::EASY) return 2;
        if (difficulty == mj::difficulty_level::NORMAL) return 4;
        
        return 6;
    }

    int spawn_time(mj::difficulty_level difficulty) {
        if (difficulty == mj::difficulty_level::EASY) return 15; 
        if (difficulty == mj::difficulty_level:: NORMAL) return 12;
        return 8;
    }
}

MJ_GAME_LIST_ADD(dna::dna_get_hooked) 
MJ_GAME_LIST_ADD_CODE_CREDITS(code_credits)
MJ_GAME_LIST_ADD_GRAPHICS_CREDITS(graphics_credits)
MJ_GAME_LIST_ADD_MUSIC_CREDITS(music_credits)
MJ_GAME_LIST_ADD_SFX_CREDITS(sfx_credits)

namespace dna {
    static constexpr bn::point PLAYER_START = {-100, 0};

    static constexpr int INITIAL_TIMER = 30; 

    dna_get_hooked::dna_get_hooked([[maybe_unused]] int completed_games, [[maybe_unused]] const mj::game_data& data) :
    mj::game("dna"), 
    _player(Player(PLAYER_START, 2, PLAYER_SIZE)),
    _spawn_interval(spawn_time(recommended_difficulty_level(completed_games, data))),
    _timer(_spawn_interval), 
    _hit(false), 
    _enemies(),
    _enemy_speed(enemy_speed(recommended_difficulty_level(completed_games, data))), 
    _background(bn::regular_bg_items::dna_background.create_bg(0, 0)) {
        play_sound(bn::sound_items::dna_background_music, completed_games, data);
    }

    bn::string<16> dna_get_hooked::title() const {
        return "Survive";
    }

    int dna_get_hooked::total_frames() const {
        return 600; 
    }

    mj::game_result dna_get_hooked::play([[maybe_unused]] const mj::game_data& data) {
        _player.update();
        _timer--; 

        if (_timer <= 0 && !_enemies.full()) {
            _timer = _spawn_interval; 
            _enemies.emplace_back(data.random, _enemy_speed, ENEMY_SIZE);
        }

        for (AquaticLife& e : _enemies) {
            if (e.update(_player)) {
                _hit = true; 
            }
        } 

        bn::erase_if(_enemies, [](const AquaticLife& e) { return e.is_offscreen(); });
        // Geeks for Geeks Lambda Function - Erase If
        //  If player has harpoon     Erase an enemy if (reference) aquatic life e's hitbox intersetcs the player's harpoon hitbox
        if (_player.getHarpoon()) bn::erase_if(_enemies, [&](const AquaticLife& e) { return e.getHitbox().intersects(_player.getHarpoon()->getHitbox()); });
        
        mj::game_result result(_hit, false); 
        return result; 
    }

    bool dna_get_hooked::victory() const {
        return !_hit;
    }

    void dna_get_hooked::fade_in([[maybe_unused]] const mj::game_data& data)
    {
    }

    void dna_get_hooked::fade_out([[maybe_unused]] const mj::game_data& data)
    {
    }
}