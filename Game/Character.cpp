#include "Character.h"

Character::Character(int start_x, int start_y, int health) {
	_x = start_x;
	_y = start_y;
	_hp = health;
	_maxhp = health;
}

int Character::get_maxhp() const {
	return _maxhp;
}
int Character::get_hp() const {
	return _hp;
}
int Character::get_x() const {
	return _x;
}
int Character::get_y() const {
	return _y;
}
Character::~Character() {
}