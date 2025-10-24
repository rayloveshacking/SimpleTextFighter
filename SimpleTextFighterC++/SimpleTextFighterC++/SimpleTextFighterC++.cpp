// Learning C++ 
// Exercise 02_03
// Using Variables, by Eduardo Corpeño 

#include <iostream>
#include <string>
#include <ctime>
#include <memory>

class Weapon {
public:
    // These attributes are public so they are accessible by Characters
    std::string name;
    int damage;
    // Default constructor that uses no arguments
    Weapon() {
        name = "Fists";
        damage = 5;
    }
    // Constructor that uses arguments
    Weapon(std::string n, int dmg) {
        name = n;
        damage = dmg;
    };
};

class Character {
protected:
    std::string name;
    int max_health;
    int health;
    int damage;
    Weapon weapon;

public:
    Character(std::string char_name, int char_max_health, int char_damage, Weapon weap) : weapon(weap) {
        name = char_name;
        max_health = char_max_health;
        health = char_max_health;
        damage = char_damage;
    }
    void displayStatus() {
        std::cout << "Character: " << name << std::endl;
        std::cout << "Health: " << health << "/" << max_health << std::endl;
        std::cout << "Damage: " << damage << std::endl;
    }

    int get_health() {
        return health;
    }

    void attack(Character& target) {
        std::cout << name << " attacks with " << weapon.name << "\n";
        int damage = weapon.damage;
        if (rand() % 10 == 0) {
            damage *= 2;
            std::cout << "Critical hit!" << "\n";
        }
        target.health -= damage;
        std::cout << "It deals " << damage << " damage to " << target.name << "!\n";
        std::cout << "\n";
    }

    std::string get_name() {
        return name;
    }
};

class Player : public Character {
public:
    Player(std::string n, int hp, int dmg, Weapon w) : Character(n, hp, dmg, w) {}

    void heal() {
        health += 30;
        std::cout << " healed for 30 health points!" << std::endl;
    }

    std::string choose_action() {
        std::cout << "1. Attack" << "\n";
        std::cout << "2. Heal" << "\n";
        std::cout << "Choose your action: ";

        std::string choice;
        std::cin >> choice;
        while (choice != "1" && choice != "2") {
            std::cout << "Invalid choice. Please choose again: ";
            std::cin >> choice;
        }
        std::cout << std::endl;

        return choice;
    }

    void player_turn(Character& target) {
        std::string action = choose_action();
        if (action == "1") {
            attack(target);
        }
        else if (action == "2") {
            heal();
        }
    }
};

int main() {
    srand(time(0));
    Character orc("Orc", 100, 25, Weapon());
    Player player("Hero", 100, 15, Weapon());
    while (true) {
        std::cout << player.get_name() << " HP: " << player.get_health() << std::endl;
        std::cout << orc.get_name() << " HP: " << orc.get_health() << std::endl;
        player.player_turn(orc);
        if (orc.get_health() <= 0) {
            std::cout << player.get_name() << " wins!" << "\n";
            break;
        }
        orc.attack(player);
        if (player.get_health() <= 0) {
            std::cout << orc.get_name() << " wins!" << "\n";
            break;
        }
    }

    std::cout << std::endl << std::endl;
    return (0);
}
