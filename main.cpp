#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <clocale>
#include <cstdlib>
#include <stdexcept>

using namespace std;

class Hero {
private:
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

    int getMaxHP() const {
        return maxHP;
    }

    bool isDefending() const {
        return Defend;
    }

    bool setState(int currentHP, bool defending) {
        if (currentHP < 0 || currentHP > maxHP) {
            return false;
        }

        HP = currentHP;
        Defend = defending;
        return true;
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

struct GameSave {
    int playerIndex;
    int opponentIndex;
    int playerHP;
    int opponentHP;
    bool playerDefending;
    bool opponentDefending;
    int round;
};

string trim(string value) {
    size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

string getJsonValue(const string& line, const string& key) {
    string quotedKey = "\"" + key + "\"";
    size_t keyPosition = line.find(quotedKey);
    if (keyPosition == string::npos) {
        return "";
    }

    size_t colonPosition = line.find(':', keyPosition + quotedKey.length());
    if (colonPosition == string::npos) {
        return "";
    }

    size_t valueStart = colonPosition + 1;
    size_t valueEnd = line.find(',', valueStart);
    if (valueEnd == string::npos) {
        valueEnd = line.find('}', valueStart);
    }
    if (valueEnd == string::npos) {
        valueEnd = line.length();
    }

    return trim(line.substr(valueStart, valueEnd - valueStart));
}

bool parseJsonInt(const string& value, int& result) {
    stringstream input(value);
    char extraSymbol;

    if (!(input >> result) || (input >> extraSymbol)) {
        return false;
    }

    return true;
}

bool parseJsonBool(const string& value, bool& result) {
    if (value == "true") {
        result = true;
        return true;
    }
    if (value == "false") {
        result = false;
        return true;
    }
    return false;
}

bool saveGame(int playerIndex, int opponentIndex, Hero* player,
              Hero* opponent, int round) {
    ofstream file("save.json");
    if (!file) {
        return false;
    }

    file << "{\n";
    file << "  \"playerIndex\": " << playerIndex << ",\n";
    file << "  \"opponentIndex\": " << opponentIndex << ",\n";
    file << "  \"playerHP\": " << player->getHP() << ",\n";
    file << "  \"opponentHP\": " << opponent->getHP() << ",\n";
    file << "  \"playerDefending\": "
         << (player->isDefending() ? "true" : "false") << ",\n";
    file << "  \"opponentDefending\": "
         << (opponent->isDefending() ? "true" : "false") << ",\n";
    file << "  \"round\": " << round << "\n";
    file << "}\n";

    return file.good();
}

bool loadGame(GameSave& save, Hero* characters[], int count) {
    ifstream file("save.json");
    if (!file) {
        return false;
    }

    GameSave loaded;
    bool hasPlayerIndex = false;
    bool hasOpponentIndex = false;
    bool hasPlayerHP = false;
    bool hasOpponentHP = false;
    bool hasPlayerDefending = false;
    bool hasOpponentDefending = false;
    bool hasRound = false;
    string line;

    while (getline(file, line)) {
        string value = getJsonValue(line, "playerIndex");
        if (!value.empty()) {
            if (!parseJsonInt(value, loaded.playerIndex)) return false;
            hasPlayerIndex = true;
        }

        value = getJsonValue(line, "opponentIndex");
        if (!value.empty()) {
            if (!parseJsonInt(value, loaded.opponentIndex)) return false;
            hasOpponentIndex = true;
        }

        value = getJsonValue(line, "playerHP");
        if (!value.empty()) {
            if (!parseJsonInt(value, loaded.playerHP)) return false;
            hasPlayerHP = true;
        }

        value = getJsonValue(line, "opponentHP");
        if (!value.empty()) {
            if (!parseJsonInt(value, loaded.opponentHP)) return false;
            hasOpponentHP = true;
        }

        value = getJsonValue(line, "playerDefending");
        if (!value.empty()) {
            if (!parseJsonBool(value, loaded.playerDefending)) return false;
            hasPlayerDefending = true;
        }

        value = getJsonValue(line, "opponentDefending");
        if (!value.empty()) {
            if (!parseJsonBool(value, loaded.opponentDefending)) return false;
            hasOpponentDefending = true;
        }

        value = getJsonValue(line, "round");
        if (!value.empty()) {
            if (!parseJsonInt(value, loaded.round)) return false;
            hasRound = true;
        }
    }

    if (!hasPlayerIndex || !hasOpponentIndex || !hasPlayerHP ||
        !hasOpponentHP || !hasPlayerDefending || !hasOpponentDefending ||
        !hasRound) {
        return false;
    }

    if (loaded.playerIndex < 0 || loaded.playerIndex >= count ||
        loaded.opponentIndex < 0 || loaded.opponentIndex >= count ||
        loaded.playerIndex == loaded.opponentIndex || loaded.round < 1 ||
        loaded.playerHP < 1 ||
        loaded.playerHP > characters[loaded.playerIndex]->getMaxHP() ||
        loaded.opponentHP < 1 ||
        loaded.opponentHP > characters[loaded.opponentIndex]->getMaxHP()) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        characters[i]->reset();
    }

    characters[loaded.playerIndex]->setState(loaded.playerHP,
                                               loaded.playerDefending);
    characters[loaded.opponentIndex]->setState(loaded.opponentHP,
                                                 loaded.opponentDefending);
    save = loaded;
    return true;
}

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

void fight(Hero* characters[], int count, int& playerIndex,
           int& opponentIndex, int& round) {
    Hero* player = characters[playerIndex];
    Hero* opponent = characters[opponentIndex];

    cout << "\nБой начинается: " << player->getName() << " против "
         << opponent->getName() << "!\n";

    while (true) {
        player = characters[playerIndex];
        opponent = characters[opponentIndex];

        if (!player->isAlive() || !opponent->isAlive()) {
            break;
        }

        cout << "\nРаунд " << round << " \n";
        cout << player->getName() << " HP: " << player->getHP()
             << " | " << opponent->getName() << " HP: "
             << opponent->getHP() << "\n";
        cout << "Выберите действие:\n";
        cout << "1. Атака\n";
        cout << "2. Защита\n";
        cout << "3. Сохранить игру\n";
        cout << "4. Загрузить игру\n";
        cout << "Ваш выбор: ";

        int action = readNumber(1, 4);

        if (action == 3) {
            if (saveGame(playerIndex, opponentIndex, player, opponent, round)) {
                cout << "Игра сохранена в файл save.json.\n";
            } else {
                cout << "Не удалось сохранить игру.\n";
            }
            continue;
        }

        if (action == 4) {
            GameSave loaded;
            if (loadGame(loaded, characters, count)) {
                playerIndex = loaded.playerIndex;
                opponentIndex = loaded.opponentIndex;
                round = loaded.round;
                cout << "Сохранение загружено из файла save.json.\n";
            } else {
                cout << "Не удалось загрузить сохранение. Проверьте файл save.json.\n";
            }
            continue;
        }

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
        cout << "1. Начать новый бой\n";
        cout << "2. Загрузить сохранённый бой\n";
        cout << "0. выход\n";
        cout << "Ваш выбор: ";
        int menuChoice = readNumber(0, 2);

        if (menuChoice == 0) {
            cout << "Спасибо за игру!\n";
            break;
        }

        int playerChoice;
        int opponentChoice;
        int round = 1;

        if (menuChoice == 1) {
            cout << "\nВыберите своего героя:\n";
            showHeros(characters, characterCount);
            cout << "Ваш выбор: ";
            playerChoice = readNumber(1, characterCount) - 1;

            cout << "\nВыберите соперника:\n";
            for (int i = 0; i < characterCount; i++) {
                if (i != playerChoice) {
                    characters[i]->info(i + 1);
                }
            }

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
        } else {
            GameSave loaded;
            if (!loadGame(loaded, characters, characterCount)) {
                cout << "Не удалось загрузить сохранение. Проверьте файл save.json.\n";
                continue;
            }

            playerChoice = loaded.playerIndex;
            opponentChoice = loaded.opponentIndex;
            round = loaded.round;
            cout << "Сохранение загружено из файла save.json.\n";
        }

        fight(characters, characterCount, playerChoice, opponentChoice, round);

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
