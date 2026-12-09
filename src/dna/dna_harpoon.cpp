#include "dna_harpoon.h"

#include "dna_hitbox.h"

#include "bn_sprite_items_dna_dot.h"
#include "bn_sprite_items_dna_harpoon_ani.h"
#include "bn_sprite_items_dna_harpoon.h"

namespace dna {
    Harpoon::Harpoon(bn::fixed_point starting_pos, bn::fixed speed, bn::size size) :
    _sprite(bn::sprite_items::dna_harpoon_ani.create_sprite(starting_pos)), 
    _animate(bn::create_sprite_animate_action_forever(_sprite, 10, bn::sprite_items::dna_harpoon_ani.tiles_item(), 0, 1, 2, 3, 4, 5)),
    _speed(speed), 
    _hitbox(create_hitbox(_sprite, size)), 
    _size(size) {}

    void Harpoon::update() {
        _sprite.set_x(_sprite.x() + _speed);
        _animate.update();
        _hitbox = create_hitbox(_sprite, _size);
    }

    bool Harpoon::is_offscreen() const {
        return _sprite.x() > MAX_X + _size.width(); 
    }   

    bn::rect Harpoon::getHitbox() const {
        return _hitbox; 
    }
}