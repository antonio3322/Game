#pragma once

#include "Character.h"
#include <string>

using namespace std;

class Enemy : public Character {
private:
	int _damage;
	string _name;
	char _c;
public:
	Enemy(int start_x, int start_y, int hp, int damage, string name, char c = 'G');
	char getsymbol() const override;
	int get_damage() const;
	string get_name() const;
	void take_damage(int n);
};