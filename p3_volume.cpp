// Answer 1: 
// Because postfix increment returns the OLD value before incrementing.
// The actual volume becomes 7, but the returned copy contains 6.

// Answer 2:
// The unused int parameter distinguishes postfix from prefix increment.
// Prefix has no parameter, whereas postfix has an int parameter.
#include <iostream>
#include <string>
using namespace std;
class Volume {

private:

    int level;

public:

    Volume(int level = 5);

    Volume& operator++();
    Volume operator++(int);

    Volume& operator--();
    Volume operator--(int);

    friend ostream& operator<<(ostream &out, const Volume &v);

};

// Constructor
Volume::Volume(int level) {

    if (level < 0)
        this->level = 0;
    else if (level > 10)
        this->level = 10;
    else
        this->level = level;

}

// Prefix increment
Volume& Volume::operator++() {

    if (level < 10)
        level++;
    else
        cout << "[Max volume]" << endl;

    return *this;
}

// Postfix increment
Volume Volume::operator++(int) {

    Volume temp = *this;

    ++(*this);

    return temp;
}

// Prefix decrement
Volume& Volume::operator--() {

    if (level > 0)
        level--;
    else
        cout << "[Already mute]" << endl;

    return *this;
}

// Postfix decrement
Volume Volume::operator--(int) {

    Volume temp = *this;

    --(*this);

    return temp;
}

// Friend insertion operator
ostream& operator<<(ostream &out, const Volume &v) {

    if (v.level == 0)
        out << "Mute";
    else
        out << "Volume " << v.level;

    return out;
}

int main() {

    Volume tv;

    cout << "Start: " << tv << endl;

    cout << "++tv : " << ++tv << endl;

    cout << "tv++ : " << tv++ << endl;

    cout << "Now : " << tv << endl;

    cout << "--tv : " << --tv << endl;

    cout << "tv-- : " << tv-- << endl;

    cout << "Now : " << tv << endl;

    Volume quiet(1);

    --quiet;

    cout << "Quiet: " << quiet << endl;

    --quiet;

    Volume loud(10);

    ++loud;

    cout << "Loud: " << loud << endl;

    string presses;

    cout << "Enter button presses (+ or -): ";

    cin >> presses;

    for (int i = 0; i < presses.length(); i++) {

        if (presses[i] == '+')
            ++tv;

        else if (presses[i] == '-')
            --tv;

    }

    cout << "Final: " << tv << endl;

    return 0;
}
