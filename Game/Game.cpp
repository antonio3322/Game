#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <mmsystem.h>

#include "Character.h"
#include "Player.h"
#include "Enemy.h"
#include "Levels.h"

#pragma comment(lib, "winmm.lib")

using namespace std;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

void set_сolor(int color) {
    SetConsoleTextAttribute(console, color);
}

// Музыка
void stopMusic() {
    mciSendStringA("stop music", NULL, 0, NULL);
    mciSendStringA("close music", NULL, 0, NULL);
}

void playMusic(string file) {
    stopMusic();

    string command = "open \"" + file + "\" type mpegvideo alias music";
    mciSendStringA(command.c_str(), NULL, 0, NULL);

    mciSendStringA("play music repeat", NULL, 0, NULL);
}

// Голос Санса
void playSansVoice() {
    mciSendStringA("stop sansvoice", NULL, 0, NULL);
    mciSendStringA("close sansvoice", NULL, 0, NULL);

    mciSendStringA(
        "open \"music/talk.mp3\" type mpegvideo alias sansvoice",
        NULL, 0, NULL
    );

    mciSendStringA("play sansvoice", NULL, 0, NULL);
}

void stopSansVoice() {
    mciSendStringA("stop sansvoice", NULL, 0, NULL);
    mciSendStringA("close sansvoice", NULL, 0, NULL);
}


void hpbar(int hp, int maxhp) {
    int bars = 20;
    int filled = 0;
    if (maxhp > 0) {
        filled = hp * bars / maxhp;
    }
    for (int i = 0; i < bars; i++) {
        if (i < filled) {
            set_сolor(10);
            cout << "=";
        }
        else {
            set_сolor(8);
            cout << "-";
        }
    }
    set_сolor(7);
}

int count_enemy(const vector<Enemy>& enemies) {
    int count = 0;
    for (const Enemy& enemy : enemies) {
        if (enemy.get_hp() > 0) {
            count++;
        }
    }
    return count;
}

// Рисуем карту
void map_draw(const vector<string>& map, const Player& player, const vector<Enemy>& enemies) {
    system("cls"); // очищение карты
    cout << "                    DUNGEON OF THE DEAD\n" ;
    for (int y = 0; y < map.size(); y++) {
        for (int x = 0; x < map[y].size(); x++) {
            bool enemyHere = false;
            for (const Enemy& enemy : enemies) {
                if (enemy.get_hp() > 0 && enemy.get_x() == x &&enemy.get_y() == y) {
                    set_сolor(12);
                    cout << enemy.getsymbol();
                    set_сolor(7);
                    enemyHere = true;
                    break;
                }
            }

            if (enemyHere) continue;

            if (player.get_x() == x && player.get_y() == y) {
                set_сolor(10);
                cout << "@";
                set_сolor(7);
                continue;
            }

            char obj = map[y][x];

            if (obj == '#') {
                set_сolor(8);
                cout << "#";
            }
            else if (obj == '~') {
                set_сolor(9);
                cout << "~";
            }
            else if (obj == '=') {
                set_сolor(14);
                cout << "=";
            }
            else if (obj == 'C') {
                set_сolor(14);
                cout << "C";
            }
            else if (obj == 'H') {
                set_сolor(10);
                cout << "H";
            }
            else if (obj == '>') {
                set_сolor(13);
                cout << ">";
            }
            else if (obj == 'M') {
                set_сolor(11);
                cout << "M";
            }
            else {
                set_сolor(7);
                cout << obj;
            }
            set_сolor(7);
        }
        cout << endl;
    }

    cout << "\n============================================================\n";
    cout << " HP: ";
    hpbar(player.get_hp(), player.get_maxhp());
    cout << " " << player.get_hp() << "/" << player.get_maxhp();
    cout << "\n Level: " << player.get_level();
    cout << " | EXP: " << player.get_exp()
        << "/" << player.get_exp_newlevel();
    cout << " | Gold: " << player.get_gold();
    cout << " | Damage: " << player.get_damage();
    cout << "\n Enemies remaining: " << count_enemy(enemies);
    cout << "\n\n Controls:";
    cout << "\n WASD / Arrows - Move";
    cout << "\n E - Interact";
    cout << "\n Q - Quit";
    cout << "\n============================================================\n";
}

// расстояние до объекта
bool rast(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) <= 1 && abs(y1 - y2) <= 1;
}

bool chest_zachit(int x, int y, const vector<Enemy>& enemies) {
    for (const Enemy& enemy : enemies) {
        if (enemy.get_hp() <= 0) continue;
        string name = enemy.get_name();
        if (name == "Goblin" || name == "Goblin Warrior") {
            if (rast(x, y, enemy.get_x(), enemy.get_y())) {
                return true;
            }
        }
    }
    return false;
}

void open_chest(Player& p, vector<string>& map, const vector<Enemy>& enemies) {
    int px = p.get_x();
    int py = p.get_y();
    for (int y = py - 1; y <= py + 1; y++) {
        for (int x = px - 1; x <= px + 1; x++) {
            if (y < 0 || y >= map.size()) continue;
            if (x < 0 || x >= map[y].size()) continue;
            if (map[y][x] == 'C') {
                if (chest_zachit(x, y, enemies)) {
                    cout << "\nСундук охраняет гоблин\n";
                    cout << "Сначала победи его\n";
                    return;
                }
                int gold = 10 + rand() % 41;
                p.addgold(gold);
                p.addexp(20);
                map[y][x] = ' ';
                cout << "\nYou opened the chest!\n";
                cout << "You received " << gold << " gold!\n";
                cout << "You received 20 EXP!\n";
                return;
            }
        }
    }
    cout << "\nThere is nothing nearby to interact with.\n";
}

// Магазин
void shop(Player& player) {
    while (true) {
        system("cls");
        cout << "                                    \n";
        cout << "             Chop\n";
        cout << "                                    \n";
        cout << "Your gold: " << player.get_gold() << "\n\n";
        cout << "1. Health potion (+50 HP) - 30 gold\n";
        cout << "2. Weapon upgrade (+5 damage) - 100 gold\n";
        cout << "3. Increase max HP (+20 HP) - 100 gold\n";
        cout << "0. Leave shop\n";
        cout << "\nChoose: ";
        char choice = _getch();
        if (choice == '0') {
            break;
        }
        if (choice == '1') {
            if (player.gold_to_traid(30)) {
                player.heal(50);
                player.addgold(-30);
                cout << "\nYou bought a health potion!\n";
            }
            else {
                cout << "\nNot enough gold!\n";
            }
        }
        else if (choice == '2') {
            if (player.gold_to_traid(100)) {
                player.damage_plus(5);
                player.addgold(-100);
                cout << "\nYour weapon is stronger now!\n";
            }
            else {
                cout << "\nNot enough gold!\n";
            }
        }
        else if (choice == '3') {
            if (player.gold_to_traid(100)) {
                player.maxhp_plus(20);
                player.addgold(-100);
                cout << "\nYour maximum HP increased!\n";
            }
            else {
                cout << "\nNot enough gold!\n";
            }
        }
        else {
            continue;
        }
        _getch();
    }
}

bool shop_near(const Player& player, const vector<string>& map) {
    for (int y = player.get_y() - 1; y <= player.get_y() + 1; y++) {
        for (int x = player.get_x() - 1; x <= player.get_x() + 1; x++) {
            if (y < 0 || y >= map.size()) continue;
            if (x < 0 || x >= map[y].size()) continue;
            if (map[y][x] == 'M') {
                return true;
            }
        }
    }
    return false;
}


void interact(Player& player, vector<string>& map, const vector<Enemy>& enemies) {
    if (shop_near(player, map)) {
        shop(player);
        return;
    }
    open_chest(player, map, enemies);
}

vector<string> art_enemy(const Enemy& enemy) {
    if (enemy.get_name() == "Goblin") {
        return {
            "       ,      ,",
            "      /(.-\"\"-.)\\",
            "      |  o  o  |",
            "      |   <>   |",
            "       \\  --  /",
            "        |____|",
            "       /|    |\\",
            "      / |    | \\",
            "     /  |____|  \\",
            "        /    \\",
            "       /      \\",
            "      /________\\",
            "       /      \\",
            "      /________\\"
        };
    }

    if (enemy.get_name() == "Skeleton") {
        return {
            "        .-.",
            "       (o.o)",
            "        |=|",
            "      __|_|__",
            "     /  ___  \\",
            "    |  /   \\  |",
            "    | |     | |",
            "    | |     | |",
            "     \\ \\___/ /",
            "      \\_____/",
            "        | |",
            "       /| |\\",
            "      / | | \\",
            "        / \\"
        };
    }

    if (enemy.get_name() == "Strong Skeleton" ||
        enemy.get_name() == "Skeleton Warrior") {
        return {
            "       .-.-.",
            "      (o   o)",
            "       | ^ |",
            "    ___|___|___",
            "   /  /|   |\\  \\",
            "  /  / |___| \\  \\",
            " |  |  /   \\  |  |",
            " |  | |     | |  |",
            " |  | |_____| |  |",
            "  \\  \\_______/  /",
            "   \\____| |____/",
            "       /| |\\",
            "      / | | \\",
            "        / \\"
        };
    }

    if (enemy.get_name() == "Goblin Warrior") {
        return {
            "       ,      ,",
            "      /(.-\"\"-.)\\",
            "      |  O  O  |",
            "      |   <>   |",
            "       \\  --  /",
            "      __|____|__",
            "     /  |    |  \\",
            "    /___|____|___\\",
            "       /|    |\\",
            "      / |    | \\",
            "     /  |____|  \\",
            "        /    \\",
            "       /      \\",
            "      /________\\"
        };
    }

    if (enemy.get_name() == "DARK LORD" ||
        enemy.get_name() == "Sans") {
        return {
            "          .-=========-.",
            "         /  .-'''-.    \\",
            "        |  /  _ _  \\    |",
            "        | |  (o o)  |   |",
            "        | |    ^    |   |",
            "         \\ \\  ---  /   /",
            "          '._     _.'",
            "        .---|     |---.",
            "       /    |_____|    \\",
            "      |    /|     |\\    |",
            "      |   / |     | \\   |",
            "      |  |  |     |  |  |",
            "       \\ |  |_____|  | /",
            "        '._/       \\_.'"
        };
    }
}

void dialog() {
    stopMusic();

    vector<string> d = {
        "привет, чувак.",
        "долго же ты сюда шел.",
        "знаешь, я тут подумал...",
        "ты победил столько монстров.",
        "собрал золото, прокачался...",
        "но есть одна проблема.",
        "ты забыл самое главное.",
        "...",
        "ты ведь понимаешь, что это была",
        "всего лишь разминка?",
        "ладно, не буду тебя задерживать.",
        "у меня вообще-то сегодня выходной.",
        "но раз уж ты пришел...",
        "ПРИШЛО ВРЕМЯ ПРОВЕРИТЬ ТВОЮ",
        "УДАЧУ, ЧЕМПИОН."
    };

    for (int i = 0; i < d.size(); i++) {
        system("cls");

        set_сolor(11);

        cout << "\n";
        cout << "============================================\n";
        cout << "              ??? APPEARED\n";
        cout << "============================================\n\n";

        cout << "              .-=========-.\n";
        cout << "             /  .-'''-.    \\\n";
        cout << "            |  /  _ _  \\    |\n";
        cout << "            | |  (o o)  |   |\n";
        cout << "            | |    ^    |   |\n";
        cout << "             \\ \\  ---  /   /\n";
        cout << "              '._     _.'\n";
        cout << "                |     |\n";
        cout << "               /|_____|\\";

        set_сolor(7);

        cout << "\n\n";

        if (i >= 13) {
            set_сolor(14);
        }
        else {
            set_сolor(11);
        }

        cout << " SANS:\n\n";
        cout << " " << d[i] << "\n\n";

        set_сolor(7);
        cout << " Нажми любую клавишу для продолжения...";

        // Голос запускается при каждой новой реплике
        stopSansVoice();
        playSansVoice();

        _getch();
    }

    stopSansVoice();

    system("cls");
    set_сolor(14);

    cout << "          FINAL BATTLE IS STARTING!\n";

    set_сolor(7);
    cout << "\nPress any key to fight";
    _getch();

    playMusic("music/boss.mp3");
}

int battle(Player& player, Enemy& enemy) {

    bool boss = enemy.get_name() == "DARK LORD" ||
        enemy.get_name() == "Sans";

    if (boss) {
        playMusic("music/boss.mp3");
    }
    else {
        playMusic("music/battle.mp3");
    }

    while (player.get_hp() > 0 && enemy.get_hp() > 0) {

        system("cls");

        cout << "                                                \n";
        cout << "                    BATTLE\n";
        cout << "                                                \n\n";
        vector<string> art = art_enemy(enemy);
        vector<string> info = {
            "ENEMY: " + enemy.get_name(),
            "Enemy HP: " + to_string(enemy.get_hp()),
            "",
            "PLAYER",
            "Your HP: " + to_string(player.get_hp()) + "/" + to_string(player.get_maxhp()),
            "Damage: " + to_string(player.get_damage()),
            "",
            "Choose your action:",
            "",
            "1. Attack",
            "",
            "2. Run away",
            "",
            ""
        };

        for (int i = 0; i < 14; i++) {
            cout << left << setw(28) << info[i];
            set_сolor(12);
            cout << art[i] << endl;
            set_сolor(7);
        }

        char choice = _getch();

        if (choice == '1') {
            int damage = player.get_damage();
            if (rand() % 100 < 15) {
                damage *= 2;

                set_сolor(14);
                cout << "\nКритический удар!\n";
                set_сolor(7);
            }

            enemy.take_damage(damage);

            cout << "\nYou dealt " << damage << " damage!\n";
            if (enemy.get_hp() <= 0) {
                cout << "\nEnemy defeated!\n";
                player.addgold(30);
                player.addexp(50);
                cout << "\nYou received 30 gold!\n";
                cout << "You received 50 EXP!\n";
                cout << "\nНажмите любую кнопку...";
                _getch();
                return 1;
            }
            int enemyDamage = enemy.get_damage();
            if (rand() % 100 < 15) {
                enemyDamage *= 2;
                set_сolor(12);
                cout << "\nENEMY CRITICAL HIT!\n";
                set_сolor(7);
            }

            player.take_damage(enemyDamage);

            cout << "\nEnemy dealt "
                << enemyDamage << " damage!\n";

            if (player.get_hp() <= 0) {
                return -1;
            }

            cout << "\nНажмите любую кнопку...";
            _getch();
        }

        else if (choice == '2') {

            if (boss) {
                cout << "\nYou cannot escape from the final boss!\n";
                cout << "\nНажмите любую кнопку...";
                _getch();
            }
            else {
                cout << "\nYou escaped!\n";
                cout << "\nНажмите любую кнопку...";
                _getch();
                return 0;
            }
        }
    }
    return -1;
}

void game_over() {
    system("cls");
    set_сolor(12);

    cout << "\n";
    cout << "               GAME OVER\n";

    set_сolor(7);

    cout << "\nYou have been defeated...\n";
    _getch();
}

// Экран победы
void victory() {
    system("cls");
    set_сolor(14);
    cout << "\n";
    cout << "               VICTORY!\n";


    set_сolor(7);

    cout << "\nYou defeated the final boss!\n";
    cout << "The dungeon is finally free!\n";

    cout << "\nPress any key to exit...";
    _getch();
}

int main() {
    setlocale(LC_ALL, "RU");
    srand((unsigned int)time(0));
    Player player(2, 2);
    playMusic("music/grany.mp3");
    for (int levelNumber = 3; levelNumber <= 7; levelNumber++) {
        Level currentLevel = get_level(levelNumber);
        vector<string> map = currentLevel.map;
        vector<Enemy> enemies = currentLevel.enemies;

        if (levelNumber == 7) {
            dialog();
        }
        player.new_position(currentLevel.start_x,
            currentLevel.start_y);
        while (true) {
            map_draw(map, player, enemies);
            if (player.get_hp() <= 0) {
                stopMusic();
                game_over();
                return 0;
            }
            char command = _getch();
            if (command == 'q' || command == 'Q') {
                stopMusic();
                return 0;
            }
            if (command == 'e' || command == 'E') {
                interact(player, map, enemies);
                cout << "\nНажмите любую кнопку...";
                _getch();
                continue;
            }
            int old_x = player.get_x();
            int old_y = player.get_y();

            player.move(command, map);

            int px = player.get_x();
            int py = player.get_y();

            if (map[py][px] == 'H') {
                player.heal(50);
                map[py][px] = ' ';
                system("cls");
                cout << "You restored 50 HP!\n";
                cout << "\nНажмите любую кнопку...";
                _getch();
            }

            bool fought = false;

            for (int i = 0; i < enemies.size(); i++) {
                if (enemies[i].get_hp() <= 0) continue;
                if (player.get_x() == enemies[i].get_x() &&
                    player.get_y() == enemies[i].get_y()) {
                    fought = true;
                    int res = battle(player, enemies[i]);
                    playMusic("music/grany.mp3");
                    if (res == 0) {
                        player.new_position(old_x, old_y);
                    }
                    if (res == -1) {
                        stopMusic();
                        game_over();
                        return 0;
                    }
                    break;
                }
            }
            if (fought) {
                continue;
            }
            px = player.get_x();
            py = player.get_y();

            if (map[py][px] == '>') {
                if (count_enemy(enemies) > 0) {
                    player.new_position(old_x, old_y);

                    system("cls");

                    cout << "Вы не можете покинуть уровень!\n";
                    cout << "Победите всех врагов!\n";
                    cout << "\nВрагов осталось: " << count_enemy(enemies);

                    cout << "\n\nНажмите любую клавишу...";
                    _getch();

                    continue;
                }
                break;
            }
        }
        if (levelNumber == 7) {
            stopMusic();
            victory();
            return 0;
        }
        system("cls");
        cout << "========================================\n";
        cout << "             LEVEL COMPLETED!\n";
        cout << "========================================\n";

        cout << "\nYou completed level " << levelNumber << "!\n";
        cout << "\nPress any key to continue...";
        _getch();
    }

    stopMusic();

    return 0;
}
