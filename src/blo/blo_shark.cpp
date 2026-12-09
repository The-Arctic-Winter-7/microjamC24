#include <bn_sprite_animate_actions.h>

#include "bn_sound_items.h"
#include "blo/blo_shark.h"
#include "bn_sprite_items_blo_shark.h"
#include "bn_sprite_items_blo_seal.h"
#include "bn_sprite_items_blo_press_a.h"

namespace blo
{
    shark::shark(bn::fixed_point starting_position, const bn::array<bn::fixed_point, max_fakeouts> &fakeout_positions, int window, int fakeout_count, bool has_seal_fakeout) : _sprite(bn::sprite_items::blo_shark.create_sprite(starting_position)),
                                                                                                                                                                               _seal_sprite(bn::sprite_items::blo_seal.create_sprite(starting_position)),
                                                                                                                                                                               _seal_animation(bn::create_sprite_animate_action_once(
                                                                                                                                                                                   _seal_sprite,
                                                                                                                                                                                   10,
                                                                                                                                                                                   bn::sprite_items::blo_seal.tiles_item(), 0, 1, 2)),
                                                                                                                                                                               _prompt_sprite(bn::sprite_items::blo_press_a.create_sprite(starting_position)),
                                                                                                                                                                               _fakeout_positions(fakeout_positions),
                                                                                                                                                                               _window(window),
                                                                                                                                                                               _fakeout_count(fakeout_count),
                                                                                                                                                                               _has_seal_fakeout(has_seal_fakeout)
    {
        // Set the shark sprite to use the first frame in the animation
        _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 0);

        // Hide shark, seal sprite, and A button prompt at launch (fixes bug)
        _sprite.set_visible(false);
        _seal_sprite.set_visible(false);
        _prompt_sprite.set_visible(false);
    }

    void shark::update()
    {
        _frames++;

        // Check how long we have to pop the shark out of the water
        int frames_since_emerge = _frames - _emerge_start; // Starts at -180 and raises by 1 each frame

        // If the emerging stage hasn't started, hide the shark
        if (frames_since_emerge < 0)
        {
            _emerge_stage = stage::submerged;
        }
        else if (is_seal_fakeout()) // High difficulty only
        {
            _update_seal_round(frames_since_emerge);
        }
        else
        {
            _update_shark_round(frames_since_emerge);
        }

        _update_sprite();
        _update_prompt();
        _play_stage_sound();

        _last_emerge_stage = _emerge_stage;
    }

    void shark::_update_sprite()
    {
        if (_emerge_stage == stage::submerged || _emerge_stage == stage::seal) // Shark is either fully submerged or it's a seal round
        {
            // Hide shark sprite at emergence level 0
            _sprite.set_visible(false);
        }
        // Check which shark frame to show (depending on emerge stage)
        else if (_emerge_stage == stage::peeking)
        {
            // Set the shark sprite to use the first frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 0);
            _sprite.set_visible(true);
        }
        else if (_emerge_stage == stage::rising)
        {
            // Set the shark sprite to use the second frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 1);
            _sprite.set_visible(true);
        }
        else
        {
            // Set the shark sprite to use the third frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 2);
            _sprite.set_visible(true);
        }
    }

    void shark::_play_stage_sound()
    {
        if (_emerge_stage != _last_emerge_stage)
        {
            if (_emerge_stage == stage::peeking)
            {
                bn::sound_items::blo_shark1.play();
            }
            else if (_emerge_stage == stage::rising)
            {
                bn::sound_items::blo_shark2.play();
            }
            else if (_emerge_stage == stage::emerged)
            {
                bn::sound_items::blo_shark3.play();
            }
            else if (_emerge_stage == stage::seal)
            {
                bn::sound_items::blo_seal.play();
            }
        }
    }

    void shark::_update_prompt()
    {
        bool show = is_emerged();
        _prompt_sprite.set_visible(show);

        if (show)
        {
            // Loop through the animation frames
            // % wraps the count back to 0 so the frame always stays 0 or 1
            int frame = (_prompt_timer / prompt_frame_length) % prompt_frame_count;
            _prompt_sprite.set_tiles(bn::sprite_items::blo_press_a.tiles_item(), frame);

            // Float the prompt above the shark's head
            _prompt_sprite.set_position(_sprite.position() + bn::fixed_point(0, -32));

            _prompt_timer++;
        }
        else
        {
            // Restart the animation next time it appears
            _prompt_timer = 0;
        }
    }

    void shark::_update_shark_round(int frames_since_emerge)
    {
        // t = frames left over after the phases we've already finished
        int t = frames_since_emerge;
        const int fast_build_up = fast_frames_per_stage * 2;

        // Slow build-up the first time
        if (t < frames_per_stage)
        {
            _emerge_stage = stage::peeking; // first 30 frames
            return;
        }
        if (t < frames_per_stage * 2)
        {
            _emerge_stage = stage::rising; // next 30 frames
            return;
        }
        t -= frames_per_stage * 2; // slow build-up done, t restarts at 0

        // Each fakeout: duck down, move, then re-emerge faster
        for (int i = 0; i < _fakeout_count; ++i)
        {
            if (t < _fakeout_length)
            {
                _emerge_stage = stage::submerged;            // hide underwater
                _sprite.set_position(_fakeout_positions[i]); // move to the next spot
                return;
            }
            t -= _fakeout_length; // duck phase done

            if (t < fast_frames_per_stage)
            {
                _emerge_stage = stage::peeking; // fast peek
                return;
            }
            if (t < fast_build_up)
            {
                _emerge_stage = stage::rising; // fast rise
                return;
            }
            t -= fast_build_up; // this fakeout done, t restarts for the next one
        }

        // All fakeouts done: shark is up and the player has _window frames to hit A
        if (t < _window)
        {
            _emerge_stage = stage::emerged;
        }
        else
        {
            // Too slow: the shark dives and steals the snack
            _emerge_stage = stage::submerged;
            _snack_stolen = true;
        }
    }

    void shark::_update_seal_round(int frames_since_emerge)
    {
        _emerge_stage = stage::seal;

        // Show seal and play animation once
        _seal_sprite.set_visible(true);

        if (!_seal_animation.done())
        {
            _seal_animation.update();
        }

        // Checks if the frames since emerge started is greater than the max it can be for the hit window
        // (frames_per_stage * 2 is just to buffer the frames out to the correct counter)
        bool seal_round_over = frames_since_emerge >= frames_per_stage * 2 + _window;
        if (seal_round_over)
        {
            _seal_sprite.set_visible(false);

            // Survived the seal without hitting it
            if (!_snack_stolen)
            {
                _seal_survived = true;
            }
        }
    }

    void shark::bonk()
    {
        if (is_seal_fakeout())
        {
            // Hitting seal loses the game
            _snack_stolen = true;

            // Only count it as a seal bonk if the seal is actually on screen
            _bonked_seal = _emerge_stage == stage::seal;
        }
        else if (is_emerged())
        {
            _bonked = true;
        }
        else
        {
            _snack_stolen = true;
        }
    }

    bool shark::snack_stolen() const
    {
        return _snack_stolen;
    }

    bool shark::seal_survived() const
    {
        return _seal_survived;
    }

    bool shark::bonked_seal() const
    {
        return _bonked_seal;
    }

    bool shark::bonked() const
    {
        return _bonked;
    }

    bool shark::is_emerged() const
    {
        return _emerge_stage == stage::emerged;
    }

    bn::fixed_point shark::position() const
    {
        return _sprite.position();
    }

    bool shark::is_seal_fakeout() const
    {
        return _has_seal_fakeout;
    }
}