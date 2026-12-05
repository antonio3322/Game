#include "Enemy.h"

using namespace std;

Enemy::Enemy(int start_x, int start_y, int hp, int damage, string name, char c) : Character(start_x, start_y, hp) {
	_damage = damage;
	_name = name;
	_c = c;
}

char Enemy::getsymbol() const {
	return _c;
}

int Enemy::get_damage() const {
	return _damage;
}

string Enemy::get_name() const {
	return _name;
}

void Enemy::take_damage(int n) {
	_hp -= n;
	if (_hp < 0) {
		_hp = 0;
	}
}