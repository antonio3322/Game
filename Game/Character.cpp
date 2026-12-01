#include "Character.h"

Character::Character(int start_x, int start_y, int health) {
	x = start_x;
	y = start_y;
	hp = health;
	maxhp = health;
}

int Character::get_maxhp() const {
	return maxhp;
}
int Character::get_hp() const {
	return hp;
}
int Character::get_x() const {
	return x;
}
int Character::get_y() const {
	return y;
}
Character::~Character() {
}