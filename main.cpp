#include <iostream>
#include <vector>
#include <windows.h>
using namespace std;

void showMenu();
void getScore(bool moveA, bool moveB, int& scoreA, int& scoreB);
void showStrategies(const vector<class Strategy*>& strategies);
void playMatch(Strategy* strategyA, Strategy* strategyB, int rounds = 10);

class Strategy {
public:
    virtual ~Strategy() {}
    virtual bool cooperate(int round,
        const vector<bool>& my_history,
        const vector<bool>& opponent_history) const = 0;
    virtual string getName() const = 0;
    virtual Strategy* clone() const = 0;
};

class AlwaysCooperate : public Strategy {
public:
    bool cooperate(int, const vector<bool>&, const vector<bool>&) const override {
        return true;
    }
    string getName() const override {
        return "Always Cooperates";
    }
    Strategy* clone() const override {
        return new AlwaysCooperate;
    }
};

class AlwaysDefect : public Strategy {
public:
    bool cooperate(int, const vector<bool>&, const vector<bool>&) const override {
        return false;
    }
    string getName() const override {
        return "Always Defects";
    }
    Strategy* clone() const override {
        return new AlwaysDefect;
    }
};

class TitForTat : public Strategy {
public:
    bool cooperate(int round, const vector<bool>&, const vector<bool>& opponent_history) const override {
        if (round == 0) return true;
        return opponent_history[round - 1];
    }
    string getName() const override {
        return "Tit for Tat";
    }
    Strategy* clone() const override {
        return new TitForTat;
    }
};

class RandomStrategy : public Strategy {
public:
    bool cooperate(int, const vector<bool>&, const vector<bool>&) const override {
        return rand() % 2 == 0;
    }
    string getName() const override {
        return "Random Strategy";
    }
    Strategy* clone() const override {
        return new RandomStrategy;
    }
};

class TwoTitsForTat : public Strategy {
public:
    bool cooperate(int round, const vector<bool>&, const vector<bool>& opponent_history) const override {
        if (round == 0) return true;
        if (round >= 2 && !opponent_history[round - 1] && !opponent_history[round - 2])
            return false;
        return true;
    }
    string getName() const override {
        return "Two Tits for Tat";
    }
    Strategy* clone() const override {
        return new TwoTitsForTat;
    }
};

class GrimTrigger : public Strategy {
public:
    bool cooperate(int round, const vector<bool>&, const vector<bool>& opponent_history) const override {
        for (int i = 0; i < round; ++i)
            if (!opponent_history[i]) return false;
        return true;
    }
    string getName() const override {
        return "Grim Trigger";
    }
    Strategy* clone() const override {
        return new GrimTrigger;
    }
};

void playMatch(Strategy* strategyA, Strategy* strategyB, int rounds) {
    vector<bool> historyA, historyB;
    int scoreA = 0, scoreB = 0;

    for (int round = 0; round < rounds; ++round) {
        bool moveA = strategyA->cooperate(round, historyA, historyB);
        bool moveB = strategyB->cooperate(round, historyB, historyA);

        int sA = 0, sB = 0;
        getScore(moveA, moveB, sA, sB);
        scoreA += sA;
        scoreB += sB;

        historyA.push_back(moveA);
        historyB.push_back(moveB);

        cout << "Round " << round + 1 << ":\n";
        cout << strategyA->getName() << ": " << (moveA ? "Cooperates" : "Defects") << "\n";
        cout << strategyB->getName() << ": " << (moveB ? "Cooperates" : "Defects") << "\n";
        cout << strategyA->getName() << " gets " << sA << " points\n";
        cout << strategyB->getName() << " gets " << sB << " points\n\n";
    }

    cout << "=== Final Score ===\n";
    cout << strategyA->getName() << ": " << scoreA << "\n";
    cout << strategyB->getName() << ": " << scoreB << "\n";

    if (scoreA > scoreB) cout << strategyA->getName() << " wins!\n";
    else if (scoreB > scoreA) cout << strategyB->getName() << " wins!\n";
    else cout << "Draw!\n";

    delete strategyA;
    delete strategyB;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Strategy*> strategies
    {
        new AlwaysCooperate(),
        new AlwaysDefect(),
        new TitForTat(),
        new RandomStrategy(),
        new TwoTitsForTat(),
        new GrimTrigger()
    };

    Strategy* selectedA = nullptr;
    Strategy* selectedB = nullptr;

    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
        case 1: {
            showStrategies(strategies);
            int index; cin >> index;
            if (index < 1 || index >(int)strategies.size()) {
                cout << "Invalid choice. Choose strategy from 1 to " << strategies.size() << ".\n";
            }
            else {
                delete selectedA;
                selectedA = strategies[index - 1]->clone();
                cout << "You selected: " << strategies[index - 1]->getName() << "\n";
            }
            break;
        }
        case 2: {
            showStrategies(strategies);
            int index; cin >> index;
            if (index < 1 || index >(int)strategies.size()) {
                cout << "Invalid choice. Choose strategy from 1 to " << strategies.size() << ".\n";
            }
            else {
                delete selectedB;
                selectedB = strategies[index - 1]->clone();
                cout << "You selected: " << strategies[index - 1]->getName() << "\n";
            }
            break;
        }
        case 3: {
            if (!selectedA || !selectedB) {
                cout << "Select both strategies first!\n";
            }
            else {
                playMatch(selectedA->clone(), selectedB->clone());
            }
            break;
        }
        case 4: {
            vector<int> totalScores(strategies.size(), 0);
            const int rounds = 1000;
            cout << "=== Tournament ===\n";

            for (size_t i = 0; i < strategies.size(); ++i) {
                for (size_t j = 0; j < strategies.size(); ++j) {
                    Strategy* a = strategies[i]->clone();
                    Strategy* b = strategies[j]->clone();

                    vector<bool> historyA, historyB;
                    int scoreA = 0, scoreB = 0;

                    for (int round = 0; round < rounds; ++round) {
                        bool moveA = a->cooperate(round, historyA, historyB);
                        bool moveB = b->cooperate(round, historyB, historyA);

                        int sA = 0, sB = 0;
                        getScore(moveA, moveB, sA, sB);
                        scoreA += sA;
                        scoreB += sB;
                        historyA.push_back(moveA);
                        historyB.push_back(moveB);
                    }

                    totalScores[i] += scoreA;
                    totalScores[j] += scoreB;

                    delete a;
                    delete b;
                }
            }

            for (size_t i = 0; i < strategies.size(); ++i) {
                cout << strategies[i]->getName() << ": " << totalScores[i] << " points\n";
            }
            break;
        }
        case 5:
            cout << "Exiting program.\n"; break;
        default:
            cout << "Invalid option. Choose from 1 to 5.\n";
        }
    } while (choice != 5);

    delete selectedA;
    delete selectedB;
    for (auto s : strategies) delete s;
}

void showMenu() {
    cout << "1. Choose first strategy\n";
    cout << "2. Choose second strategy\n";
    cout << "3. Play match\n";
    cout << "4. Tournament\n";
    cout << "5. Exit\n";
    cout << "Select an option: ";
}

void showStrategies(const vector<Strategy*>& strategies) {
    cout << "Available strategies:\n";
    for (size_t i = 0; i < strategies.size(); ++i)
        cout << i + 1 << ". " << strategies[i]->getName() << "\n";
}

void getScore(bool moveA, bool moveB, int& scoreA, int& scoreB) {
    if (moveA && moveB) { scoreA += 3; scoreB += 3; }
    else if (moveA && !moveB) { scoreB += 5; }
    else if (!moveA && moveB) { scoreA += 5; }
    else { scoreA += 1; scoreB += 1; }
}
