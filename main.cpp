#include <iostream>
#include <string>
#include <sstream>
#include <clocale>
#include <cstdlib>
#include <stdexcept>

using namespace std;

class Hero {
protected:
    string name;
    int HP ;
    int maxHP ;
    int attack;
    int armor ;
    bool Defend ;

public:
    Hero(string heroName, int startingHP, int heroAttack, int heroArmor) {
        name = heroName;
        HP = startingHP;
        maxHP = startingHP;
        attack = heroAttack;
        armor = heroArmor;
        Defend = false;
    }

    virtual ~Hero() {}

    virtual int getAttack() const {
        return attack;
    }

    string getName() const {
        return name;
    }

    int getHP() const {
        return HP;
    }

    bool isAlive() const {
        return HP > 0;
    }

    void reset() {
        HP = maxHP;
        Defend = false;
    }

    void defend() {
        Defend = true;
        cout << name << " Защищается \n";
    }

    void takeAttack(int incomingAttack) {
        int attack = incomingAttack - armor;

        if (attack < 1) {
            attack = 1;
        }

        if (Defend) {
            attack = (attack + 1) / 2;
            Defend = false;
        }

        HP = HP - attack;
        if (HP < 0) {
            HP = 0;
        }

        cout << name << " получает " << attack << " урона. HP: "
             << HP << "/" << maxHP << "\n";
    }

    void info(int number) const {
        cout << number << " - " << name
             << " HP: " << maxHP
             << ", атака: " << getAttack()
             << ", броня: " << armor << ")\n";
    }
};

class archer : public Hero {
public:
    archer() : Hero("Лучник", 80, 18, 3) {}
};

class knight : public Hero {
public:
    knight() : Hero("Рыцарь", 110, 15, 6) {}
};

class mage : public Hero {
public:
    mage() : Hero("Маг", 75, 22, 2) {}
};

int readNumber(int minimum, int maximum) {
    while (true) {
        string line;
        if (!getline(cin, line)) {
            cout << "\n Игра окончена.\n";
            exit(0);
        }

        try {
            stringstream input(line);
            int number;
            char extraSymbol;

            if (!(input >> number) || (input >> extraSymbol)) {
                throw invalid_argument("Нужно ввести целое число.");
            }

            if (number < minimum || number > maximum) {
                throw out_of_range("Число вне допустимого диапазона.");
            }

            return number;
        } catch (const exception& error) {
            cout << "Ошибка ввода: " << error.what() << " Попробуйте ещё раз: ";
        }
    }
}

void showHeros(Hero* Heros[], int count) {
    for (int i = 0; i < count; i++) {
        Heros[i]->info(i + 1);
    }
}

void fight(Hero* player, Hero* opponent) {
    int round = 1;

    cout << "\nБой начинается: " << player->getName() << " против "
         << opponent->getName() << "!\n";

    while (player->isAlive() && opponent->isAlive()) {
        cout << "\nРаунд " << round << " \n";
        cout << player->getName() << " HP: " << player->getHP()
             << " | " << opponent->getName() << " HP: "
             << opponent->getHP() << "\n";
        cout << "Выберите действие: 1. атака, 2. защита: ";

        int action = readNumber(1, 2);

        if (action == 1) {
            cout << player->getName() << " атакует!\n";
            opponent->takeAttack(player->getAttack());
        } else {
            player->defend();
        }

        if (!opponent->isAlive()) {
            break;
        }

        if (round % 3 == 0) {
            cout << opponent->getName() << " выбирает защиту.\n";
            opponent->defend();
        } else {
            cout << opponent->getName() << " атакует!\n";
            player->takeAttack(opponent->getAttack());
        }

        round++;
    }

    if (player->isAlive()) {
        cout << "\nПоздравляем! Вы победили в бою!\n";
    } else {
        cout << "\nВы проиграли сражение. Игра окончена.\n";
    }
}

int main() {
    setlocale(LC_ALL, "");

    archer archerHero;
    knight knightHero;
    mage mageHero;

    Hero* characters[3] = { &archerHero, &knightHero, &mageHero };
    const int characterCount = 3;


    while (true) {
        cout << "\nГлавное меню\n";
        cout << "1. выбрать героя и начать бой\n";
        cout << "0. выход\n";
        cout << "Ваш выбор: ";
        int menuChoice = readNumber(0, 1);

        if (menuChoice == 0) {
            cout << "Спасибо за игру!\n";
            break;
        }

        cout << "\nВыберите своего героя:\n";
        showHeros(characters, characterCount);
        cout << "Ваш выбор: ";
        int playerChoice = readNumber(1, characterCount) - 1;

        cout << "\nВыберите соперника:\n";
        for (int i = 0; i < characterCount; i++) {
            if (i != playerChoice) {
                characters[i]->info(i + 1);
            }
        }

        int opponentChoice;
        while (true) {
            cout << "Ваш выбор: ";
            opponentChoice = readNumber(1, characterCount) - 1;
            if (opponentChoice != playerChoice) {
                break;
            }
            cout << "Нельзя выбрать своего героя. Выберите другого соперника.\n";
        }

        for (int i = 0; i < characterCount; i++) {
            characters[i]->reset();
        }

        fight(characters[playerChoice], characters[opponentChoice]);

        if (!characters[playerChoice]->isAlive()) {
            break;
        }

        cout << "\n1. вернуться в главное меню, 0. выйти: ";
        if (readNumber(0, 1) == 0) {
            cout << "Спасибо за игру!\n";
            break;
        }
    }

    return 0;
}
