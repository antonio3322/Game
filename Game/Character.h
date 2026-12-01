#pragma once

class Character {
protected:
	int x;
	int y;
	int hp;
	int maxhp;
public:
	int get_maxhp() const;
	Character(int start_x, int start_y, int health);
	virtual char getsymbol() const = 0;
	int get_x() const;
	int get_y() const;
	int get_hp() const;
	virtual ~Character();
};