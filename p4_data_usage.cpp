// Error: C2804 - binary operator '<<' has too many parameters
// Reason: The operator<< is defined as a non-member function and is not declared as a friend, so it cannot access the private members of class Data.
#include <iostream>
#include <fstream>
using namespace std;

class Data {
private:
    int gb;
    int mb;

    void fix();

public:
    Data(int gb = 0, int mb = 0);

    Data operator+(const Data &d) const;

    bool operator>(const Data &d) const;

    friend ostream& operator<<(ostream &out, const Data &d);

    friend istream& operator>>(istream &in, Data &d);
};

void Data::fix() {
    gb = gb + mb / 1024;
    mb = mb % 1024;
}

Data::Data(int gb, int mb) {
    this->gb = gb;
    this->mb = mb;

    fix();
}


Data Data::operator+(const Data &d) const {
    return Data(gb + d.gb, mb + d.mb);
}


bool Data::operator>(const Data &d) const {
    int thisTotal = gb * 1024 + mb;
    int otherTotal = d.gb * 1024 + d.mb;

    return thisTotal > otherTotal;
}


ostream& operator<<(ostream &out, const Data &d) {
    out << d.gb << " GB " << d.mb << " MB";

    return out;
}


istream& operator>>(istream &in, Data &d) {
    in >> d.gb >> d.mb;

    d.fix();

    return in;
}
int main() {
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;
 
    // ---- Part B: write your code below this line ----
 
    int days;

    cout << "How many days? ";
    cin >> days;

    Data total;
    Data today;

    Data highest;
    int highestDay = 1;

    ofstream fout("C:\\Users\\HP\\Downloads\\usage.txt");

    for (int i = 1; i <= days; i++) {

        cout << "Day " << i << " usage (GB MB): ";

        cin >> today;

        total = total + today;

        fout << "Day " << i << ": " << today << endl;

        if (i == 1 || today > highest) {
            highest = today;
            highestDay = i;
        }
    }

    fout << "Total: " << total << endl;

    fout << "Highest: Day " << highestDay << endl;

    fout.close();

    return 0;
}
