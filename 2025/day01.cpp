#include <iostream>
#include <fstream>
#include <string>
using namespace std;

constexpr int DIAL_SIZE = 100;
constexpr int START_DIAL = DIAL_SIZE / 2;

int turnDial(int& dial, char direction, int distance) {
    int crossings = distance / DIAL_SIZE;
    int remainder = distance % DIAL_SIZE;
    if (direction == 'L') {
        if (dial <= remainder && dial != 0) crossings++;
        dial = (dial - remainder + DIAL_SIZE) % DIAL_SIZE;
    } else if (direction == 'R') {
        if (dial + remainder >= DIAL_SIZE && dial != 0) crossings++;
        dial = (dial + remainder) % DIAL_SIZE;
    }
    return crossings;
}

int main() {
    int totalHits = 0;
    int totalCrossings = 0;
    int dial = START_DIAL;

    ifstream in("input.txt");
    string line;
    while (getline(in, line)) {
        char direction = line[0];
        int distance = stoi(line.substr(1));
        totalCrossings += turnDial(dial, direction, distance);
        if (dial == 0) totalHits++;
    }

    cout << "Password 1: " << totalHits << endl;
    cout << "Password 2: " << totalCrossings << endl;
}