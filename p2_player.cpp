// Answer 1:
// Because operator== compares only the runs, not the names.
// Both Ali and Hamza have scored 85 runs.

// Answer 2: 
//WE did it By returning !(*this == p), which reverses the result of operator==.

#include <iostream>
#include <string>
using namespace std;

class Player {

private:

    string name;
    int runs;

public:

    Player(string name = "Unknown", int runs = 0);

    bool operator==(const Player &p) const;
    bool operator!=(const Player &p) const;
    bool operator<(const Player &p) const;
    bool operator>(const Player &p) const;

    friend ostream& operator<<(ostream &out, const Player &p);

};

// Constructor
Player::Player(string name, int runs) {
    this->name = name;
    this->runs = runs;
}

// Equality operator
bool Player::operator==(const Player &p) const {
    return runs == p.runs;
}

// Not equal operator
bool Player::operator!=(const Player &p) const {
    return !(*this == p);
}

// Less than operator
bool Player::operator<(const Player &p) const {
    return runs < p.runs;
}

// Greater than operator
bool Player::operator>(const Player &p) const {
    return runs > p.runs;
}

// Friend insertion operator
ostream& operator<<(ostream &out, const Player &p) {
    out << p.name << " (" << p.runs << " runs)";
    return out;
}

int main() {

    Player a("Ali", 85);
    Player b("Hamza", 85);
    Player c("Usman", 102);

    cout << "Player A: " << a << endl;
    cout << "Player B: " << b << endl;
    cout << "Player C: " << c << endl;

    cout << "A == B : " << (a == b ? "Yes" : "No") << endl;
    cout << "A != C : " << (a != c ? "Yes" : "No") << endl;
    cout << "A < C : " << (a < c ? "Yes" : "No") << endl;
    cout << "A > C : " << (a > c ? "Yes" : "No") << endl;

    Player best = a;

    if (b > best) best = b;
    if (c > best) best = c;

    cout << "Top scorer: " << best << endl;

    return 0;
}
