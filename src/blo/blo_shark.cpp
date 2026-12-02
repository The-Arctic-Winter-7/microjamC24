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

        //
        // Manage Emerge Stages of Shark and Seal
        //

        // If the emerging stage hasn't started, hide the shark
        if (framesSinceEmerge < 0)
        {
            _emerge_stage = 0;
        }
        else if (isSealFakeout()) // High difficulty only
        {
            // Hide shark during seal rounds
            _emerge_stage = 4;
            _sprite.set_visible(false);

            // Show seal and play animation once
            _seal_sprite.set_visible(true);

            // Play seal emerging sound
            if (framesSinceEmerge == 0) // Avoid having the sound effect be called every frame
            {
                bn::sound_items::blo_seal.play();
            }

            if (!_seal_animation.done())
            {
                _seal_animation.update();
            }

            //
            // Checks if the frames since emerge started is greater
            // than the max it can be for the hit window
            // (framesPerStage * 2 is just to buffer the frames out to the correct counter)
            bool seal_round_over = framesSinceEmerge >= framesPerStage * 2 + _window;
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

        if (_emerge_stage == 0 || _emerge_stage == 4) // Shark is either fully submerged or its a seal round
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
        }
        else if (_emerge_stage == 2)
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

        //
        // Check which sound to play for each emerge stage
        //
        if (_emerge_stage != _last_emerge_stage)
        {
            if (_emerge_stage == 1)
            {
                bn::sound_items::blo_shark1.play();
            }
            else if (_emerge_stage == 2)
            {
                bn::sound_items::blo_shark2.play();
            }
            else if (_emerge_stage == 3)
            {
                bn::sound_items::blo_shark3.play();
            }
            else if (_emerge_stage == 4)
            {
                bn::sound_items::blo_seal.play();
            }
        }

        _last_emerge_stage = _emerge_stage;
    }

    // Function to tell SharkASnack the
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