#include <iostream>
#include "Player.h"

using namespace std;

Player::Player(int start_x, int start_y) : Character(start_x, start_y, 100) {
	gold = 0;
	level = 1;
	exp = 0;
	damage = 15;
	exp_newlevel = 100;
}

char Player::getsymbol() const {
	return '@';
}

void Player::move(char c, const vector<string>& map) {
	int new_x = x;
	int new_y = y;
	if (c == 'W' || c == 'w') {
		new_y--;
	}
	else if (c == 'S' || c == 's') {
		new_y++;
	}
	else if (c == 'A' || c == 'a') {
		new_x--;
	}
	else if (c == 'D' || c == 'd') {
		new_x++;
	}

	// проверка границ
	if (new_y < 0 || new_y >= (int)map.size()) {
		return;
	}
	if (new_x < 0 || new_x >= (int)map[new_y].size()) {
		return;
	}
	if (map[new_y][new_x] == '#' || map[new_y][new_x] == '~') {
		return;
	}

	x = new_x;
	y = new_y;
}

void Player::new_position(int new_x, int new_y) {
	x = new_x;
	y = new_y;
}

void Player::addgold(int n) {
	gold += n;
}

void Player::addexp(int n) {
	exp += n;
	if (exp >= exp_newlevel) {
		exp -= exp_newlevel;
		level++;
		maxhp += 20;
		damage += 5;
		hp = maxhp;
		exp_newlevel += 50;
		cout << "       LEVEL UP!\n";
		cout << "================================\n";
		cout << "Your level: " << level << endl;
	}
}

void Player::heal(int n) {
	hp += n;
	if (hp > maxhp) {
		hp = maxhp;
	}
}

void Player::take_damage(int n) {
	hp -= n;
	if (hp < 0) {
		hp = 0;
	}
}

int Player::get_gold() const {
	return gold;
}
int Player::get_level() const {
	return level;
}
int Player::get_exp() const {
	return exp;
}
int Player::get_damage() const {
	return damage;
}
int Player::get_maxhp() const {
	return maxhp;
}
int Player::get_exp_newlevel() const {
	return exp_newlevel;
}

bool Player::gold_to_traid(int n) {
	if (gold < n) {
		return false;
	}
	return true;
}

void Player::damage_plus(int n) {
	damage += n;
}
void Player::maxhp_plus(int n) {
	maxhp += n;
	hp += n;
}