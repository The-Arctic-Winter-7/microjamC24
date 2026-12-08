#include "bar_player.h"

namespace bar
{
    bar_player::bar_player(bn::fixed player_position_x, bn::fixed player_position_y, bn::size player_size) : _sprite(bn::sprite_items::bar_ring.create_sprite(player_position_x, player_position_y)),
                                                                                                             _player_animation(bn::create_sprite_animate_action_forever(_sprite, 0, bn::sprite_items::bar_ring.tiles_item(), 0, 1, 2, 3, 4, 5, 6, 7, 0)),
                                                                                                             _size(player_size), _bounding_box(bar_create_bounding_box(_sprite, player_size / 2)),
                                                                                                             _hit(false)
    {
    }

    void bar_player::update_lower_left(bar_coin &coin)
    {
        if (bn::keypad::l_pressed() && _bounding_box.intersects(coin.get_bounding_box()))
        {
            coin.set_collided(true);
            _hit = true;
        }
        _bounding_box = bar_create_bounding_box(_sprite, _size);
    }

    void bar_player::update_lower_right(bar_coin &coin)
    {
        if (bn::keypad::r_pressed() && _bounding_box.intersects(coin.get_bounding_box()))
        {
            coin.set_collided(true);
            _hit = true;
        }
        _bounding_box = bar_create_bounding_box(_sprite, _size);
    }

    bool bar_player::is_hit() const {
        return _hit;
    }

    void bar_player::set_hit(bool condition) {
        _hit = condition;
    }

    void bar_player::update_animation() {
        _player_animation.update();
    }
}
