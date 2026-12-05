#pragma once

#include "Character.h"
#include <string>
#include <vector>

using namespace std;

class Player : public Character {
private:
	int _gold;
	int _exp;
	int _level;
	int _damage;
	int _exp_newlevel;
public:
	Player(int start_x, int start_y);
	char getsymbol() const override;
	void move(char c, const vector<string>& map);
	void new_position(int new_x, int new_y);
	void addgold(int n);
	void addexp(int n);
	void heal(int n);
	void take_damage(int n);
	int get_gold() const;
	int get_level() const;
	int get_exp() const;
	int get_damage() const;
	int get_maxhp() const;
	int get_exp_newlevel() const;
	bool gold_to_traid(int n);
	void damage_plus(int n);
	void maxhp_plus(int n);
};