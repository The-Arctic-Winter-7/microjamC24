#include "blo/blo_player.h"
#include "blo/blo_shark.h"

#include <bn_keypad.h>

#include "bn_sprite_items_blo_player.h"
#include "bn_sprite_items_blo_bonk_item.h"

namespace blo
{
    /**
     * player constructor
     */
    player::player(bn::fixed_point starting_position) : _sprite(bn::sprite_items::blo_player.create_sprite(starting_position)),
                                                        _item_sprite(bn::sprite_items::blo_bonk_item.create_sprite(-10, 20))
    {
        _item_sprite.set_z_order(-1); // Lower z order draws in front of the shark
        _item_sprite.set_visible(false);
    }

    void player::update(shark &shark)
    {
        if (bn::keypad::a_pressed())
        {
            shark.bonk();
            _item_sprite.set_position(shark.position() + bn::fixed_point(0, -10));
            _bonk_timer = bonk_length;
        }

        bool bonking = _bonk_timer > 0;

        // Frame 1 (arm raised) while bonking, otherwise frame 0 (idle)
        int frame = bonking ? 1 : 0;
        _item_sprite.set_visible(bonking);

        if (bonking)
        {
            _bonk_timer--;
        }

        _sprite.set_tiles(bn::sprite_items::blo_player.tiles_item(), frame);
    }

    void player::play_lose(bool bonked_seal)
    {
        // Let the item finish its swing so a miss still shows
        if (_bonk_timer > 0)
        {
            _bonk_timer--;
        }
        _item_sprite.set_visible(_bonk_timer > 0);

        // Frame 3 is keeping the snack but bonking the seal, frame 2 is the snack stolen
        int frame = bonked_seal ? 3 : 2;
        _sprite.set_tiles(bn::sprite_items::blo_player.tiles_item(), frame);
    }
}