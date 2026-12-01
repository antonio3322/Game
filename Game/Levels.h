#pragma once

#include <vector>
#include <string>
#include "Enemy.h"

using namespace std;

struct Level {
    vector<string> map;
    int start_x;
    int start_y;
    vector<Enemy> enemies;
};

Level get_level(int n) {

    Level level;

    if (n == 1) {
        level.map = {
            "########################",
            "#    ####              #",
            "#    #  #    ####      #",
            "#    #  #    #  #      #",
            "#    ####    #  #   C  #",
            "#          ###  ####   #",
            "####                 # #",
            "#  #    ####         # #",
            "#  #    #  #           #",
            "#  #### #  #    H      #",
            "#                    >##",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(19, 3, 50, 10, "Goblin", 'G');
        level.enemies.emplace_back(18, 8, 70, 15, "Skeleton", 'S');
    }

    else if (n == 2) {
        level.map = {
            "########################",
            "#    #        #        #",
            "#  C #  ####  #        #",
            "#    #  #  #  #  ####  #",
            "###  #  #  ####     #  #",
            "#    #              #  #",
            "# ####  ######  #####  #",
            "#        #             #",
            "#  ####  #  #####  ##  #",
            "#  #     #             #",
            "#  H     #            >#",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(12, 5, 70, 15, "Skeleton", 'S');
        level.enemies.emplace_back(18, 8, 70, 15, "Skeleton", 'S');
    }

    else if (n == 3) {
        level.map = {
            "########################",
            "#         ~~~~~     M  #",
            "#  C      ~~~~~        #",
            "#         ~~~~~        #",
            "#  ####   ~~~~~  ####  #",
            "#  #  #   =====  #  #  #",
            "#  #  #   ~~~~~  #  #  #",
            "#  ####   ~~~~~        #",
            "#         ~~~~~        #",
            "#  H      ~~~~~     C  #",
            "#         ~~~~~      >##",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(8, 5, 70, 15, "Skeleton", 'S');
        level.enemies.emplace_back(17, 7, 70, 15, "Skeleton", 'S');
        level.enemies.emplace_back(7, 9, 50, 10, "Goblin", 'G');
    }

    else if (n == 4) {
        level.map = {
            "########################",
            "#  ###           ###   #",
            "#  #               #   #",
            "#  #    ####       #   #",
            "#       #  #           #",
            "####    #  #    ####   #",
            "#       ####    #  #   #",
            "#  ####         #  #   #",
            "#  #  #    ####        #",
            "#  #  #                #",
            "#  H                 >##",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(12, 2, 50, 10, "Goblin", 'G');
        level.enemies.emplace_back(14, 6, 70, 15, "Skeleton", 'S');
        level.enemies.emplace_back(18, 9, 50, 10, "Goblin", 'G');
    }

    else if (n == 5) {
        level.map = {
            "########################",
            "#  C     #    #        #",
            "#        #    #        #",
            "#  ####  #    #  ####  #",
            "#  #  #  #    #  #  #  #",
            "#  #  #        #  #    #",
            "#  ####  ######  ####  #",
            "#                      #",
            "#  ####  ######  ####  #",
            "#  #  #        #  #    #",
            "#  H    #            >##",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(10, 2, 90, 20, "Strong Skeleton", 'S');
        level.enemies.emplace_back(8, 6, 90, 20, "Strong Skeleton", 'S');
        level.enemies.emplace_back(15, 7, 50, 10, "Goblin", 'G');
    }

    else if (n == 6) {
        level.map = {
            "########################",
            "#           ####   M   #",
            "#  C        #  #       #",
            "#  ####     #  #  #### #",
            "#     #     ####  #  # #",
            "###   #           #  # #",
            "#     ####  #####    # #",
            "#          #     #     #",
            "#  ####    #     ####  #",
            "#  H       #           #",
            "#                    >##",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(10, 4, 100, 20, "Skeleton Warrior", 'S');
        level.enemies.emplace_back(17, 6, 100, 20, "Skeleton Warrior", 'S');
        level.enemies.emplace_back(8, 8, 80, 15, "Goblin Warrior", 'G');
    }

    else if (n == 7) {
        level.map = {
            "########################",
            "#                      #",
            "#    ##          ##    #",
            "#    ##          ##    #",
            "#                      #",
            "#      #######         #",
            "#      #     #         #",
            "#      #     #         #",
            "#      #######         #",
            "#                      #",
            "#  H                   #",
            "########################"
        };

        level.start_x = 2;
        level.start_y = 2;

        level.enemies.emplace_back(18, 5, 300, 30, "DARK LORD", 'B');
    }
    return level;
}
