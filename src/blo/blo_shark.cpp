#include <bn_sprite_animate_actions.h>

#include "bn_sound_items.h"
#include "blo/blo_shark.h"
#include "bn_sprite_items_blo_shark.h"
#include "bn_sprite_items_blo_seal.h"

namespace blo
{

    /**
     * shark constructor
     *
     * @param starting_position the location to start the shark at
     */
    shark::shark(bn::fixed_point starting_position, int window, bool has_fakeout, bool has_seal_fakeout) : _sprite(bn::sprite_items::blo_shark.create_sprite(starting_position)),
                                                                                                           _seal_sprite(bn::sprite_items::blo_seal.create_sprite(starting_position)),
                                                                                                           _seal_animation(bn::create_sprite_animate_action_once(
                                                                                                               _seal_sprite,
                                                                                                               10,
                                                                                                               bn::sprite_items::blo_seal.tiles_item(), 0, 1, 2)),
                                                                                                           _window(window),
                                                                                                           _has_fakeout(has_fakeout),
                                                                                                           _has_seal_fakeout(has_seal_fakeout)
    {
        // Set the shark sprite to use the first frame in the animation
        _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 0);

        // Hide shark and seal sprite at launch (fixes bug)
        _sprite.set_visible(false);
        _seal_sprite.set_visible(false);
    }

    void shark::update()
    {
        _frames++;

        // Check how long we have to pop the shark out of the water
        const int framesPerStage = 30;
        int framesSinceEmerge = _frames - _emerge_start;

        // Check if the fakeout period ended
        bool fakeout_complete = _frames >= _fakeout_start + _fakeout_length;

        // If the emerging stage hasn't started, hide the shark
        if (framesSinceEmerge < 0)
        {
            _emerge_stage = 0;
        }
        else if (isSealFakeout()) // High difficulty only
        {
            // Hide shark during seal rounds
            _emerge_stage = 0;
            _sprite.set_visible(false);

            // Show seal and play animation once
            _seal_sprite.set_visible(true);

            // Play seal emerging sound
            bool _seal_sound_played = false;

            if (!_seal_sound_played) // Avoid having the sound effect be called every frame
            {
                bn::sound_items::blo_seal.play();
                _seal_sound_played = true;
            }

            if (!_seal_animation.done())
            {
                _seal_animation.update();
            }

            // Seal has the same window as the shark
            if (framesSinceEmerge >= framesPerStage * 2 + _window)
            {
                _seal_sprite.set_visible(false);

                // Survived the seal without hitting it
                if (!_snack_stolen)
                {
                    _seal_survived = true;
                }
            }
        }
        else if (isFakeout() && !isSealFakeout()) // Mid-High difficulty only
        {
            // Retreat from half emerged to partially emerged.
            _emerge_stage = 1;
        }
        else // Easy difficulty only
        {    // Checks if the shark is set up to fake out, and if the fakeout has ended
            if (_has_fakeout && fakeout_complete)
            {
                // After retreating, repeat the half-emerged stage.
                framesSinceEmerge -= _fakeout_length + framesPerStage;
            }

            if (framesSinceEmerge < framesPerStage)
            {
                _emerge_stage = 1;
            }
            // Stage 2 ends after 2 stages worth of frames
            else if (framesSinceEmerge < framesPerStage * 2)
            {
                _emerge_stage = 2;
            }
            // Stage 3 lasts for the hit window after the first 2 stages
            else if (framesSinceEmerge < framesPerStage * 2 + _window)
            {
                _emerge_stage = 3;
            }
            else
            {
                _emerge_stage = 0;
                _snack_stolen = true;
            }
        }

        if (_emerge_stage == 0)
        {
            // Hide shark sprite at emergence level 0
            _sprite.set_visible(false);
        }
        // Check which shark frame to show (depending on emerge stage)
        else if (_emerge_stage == 1)
        {
            // Set the shark sprite to use the first frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 0);
            _sprite.set_visible(true);

            // Play sound for emerge stage 1
            bool _stage_1_sound_played = false;

            if (!_stage_1_sound_played) // Avoid having the sound effect be called every frame
            {
                bn::sound_items::blo_shark1.play();
                _stage_1_sound_played = true;
            }
        }
        else if (_emerge_stage == 2)
        {
            // Set the shark sprite to use the second frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 1);
            _sprite.set_visible(true);

            // Play sound for emerge stage 2
            bool _stage_2_sound_played = false;

            if (!_stage_2_sound_played) // Avoid having the sound effect be called every frame
            {
                bn::sound_items::blo_shark2.play();
                _stage_2_sound_played = true;
            }
        }
        else
        {
            // Set the shark sprite to use the third frame in the animation
            _sprite.set_tiles(bn::sprite_items::blo_shark.tiles_item(), 2);
            _sprite.set_visible(true);

            // Play sound for emerge stage 3
            bool _stage_3_sound_played = false;

            if (!_stage_3_sound_played) // Avoid having the sound effect be called every frame
            {
                bn::sound_items::blo_shark3.play();
                _stage_3_sound_played = true;
            }
        }
    }

    void shark::bonk()
    {
        if (isSealFakeout())
        {
            // Hitting seal loses the game
            _snack_stolen = true;
        }
        else if (isEmerged())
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

    /**
     * Function that returns true if the shark has been hit, false if it hasnt
     *
     */
    bool shark::bonked() const
    {
        return _bonked;
    }

    /**
     * Function that returns true if the shark has fully emerged, false if it has not
     *
     */
    bool shark::isEmerged() const
    {
        return _emerge_stage == 3;
    }

    /**
     * Function that returns true if a fakeout is currently needing to happen, false if not
     *
     */
    bool shark::isFakeout() const
    {
        bool fakeout_complete = _frames >= _fakeout_start + _fakeout_length;
        bool fakeout_in_progress = _frames >= _fakeout_start;

        return !_has_seal_fakeout && _has_fakeout && fakeout_in_progress && !fakeout_complete;
    }

    /**
     * Function that returns true if a seal fakeout is currently needing to happen, false if not
     *
     */
    bool shark::isSealFakeout() const
    {
        return _has_seal_fakeout;
    }
}