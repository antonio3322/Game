#include <iostream>
#include "Player.h"

using namespace std;

Player::Player(int start_x, int start_y) : Character(start_x, start_y, 100) {
	_gold = 0;
	_level = 1;
	_exp = 0;
	_damage = 85;
	_exp_newlevel = 100;
}

char Player::getsymbol() const {
	return '@';
}

void Player::move(char c, const vector<string>& map) {
	int new_x = _x;
	int new_y = _y;

	if (c == 'W' || c == 'w' || c == 'Ц' || c == 'ц') {
		new_y--;
	}
	else if (c == 'S' || c == 's' || c == 'Ы' || c == 'ы') {
		new_y++;
	}
	else if (c == 'A' || c == 'a' || c == 'Ф' || c == 'ф') {
		new_x--;
	}
	else if (c == 'D' || c == 'd' || c == 'В' || c == 'в') {
		new_x++;
	}

	if (new_y < 0 || new_y >= (int)map.size()) return;
	if (new_x < 0 || new_x >= (int)map[new_y].size()) return;

	if (map[new_y][new_x] == '#' || map[new_y][new_x] == '~') return;

	_x = new_x;
	_y = new_y;
}

void Player::new_position(int new_x, int new_y) {
	_x = new_x;
	_y = new_y;
}

void Player::addgold(int n) {
	_gold += n;
}

void Player::addexp(int n) {
	_exp += n;
	if (_exp >= _exp_newlevel) {
		_exp -= _exp_newlevel;
		_level++;
		_maxhp += 20;
		_damage += 5;
		_hp = _maxhp;
		_exp_newlevel += 50;
		cout << "       level UP!\n";
		cout << "================================\n";
		cout << "Your level: " << _level << endl;
	}
}

void Player::heal(int n) {
	_hp += n;
	if (_hp > _maxhp) {
		_hp = _maxhp;
	}
}

void Player::take_damage(int n) {
	_hp -= n;
	if (_hp < 0) {
		_hp = 0;
	}
}

int Player::get_gold() const {
	return _gold;
}
int Player::get_level() const {
	return _level;
}
int Player::get_exp() const {
	return _exp;
}
int Player::get_damage() const {
	return _damage;
}
int Player::get_maxhp() const {
	return _maxhp;
}
int Player::get_exp_newlevel() const {
	return _exp_newlevel;
}

bool Player::gold_to_traid(int n) {
	if (_gold < n) {
		return false;
	}
	return true;
}

void Player::damage_plus(int n) {
	_damage += n;
}
void Player::maxhp_plus(int n) {
	_maxhp += n;
	_hp += n;
}