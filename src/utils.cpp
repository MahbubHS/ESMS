#include "utils.h"
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <regex>
#include <string>

using namespace std;

void printHeader(const string& title) {
    const size_t width = SCREEN_WIDTH;
    const size_t space = width - 2 - title.size();
    const string border(width, '*');
    cout << "\n" << border << "\n*" << string(space / 2, ' ') << title
         << string(space - space / 2, ' ') << "*\n" << border << "\n";
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string lowerCopy(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput closed. Exiting.\n"; exit(0); } // changes are already saved
    return trim(s);
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            long long value = stoll(s, &pos);
            if (pos == s.size() && value >= minValue && value <= maxValue) return static_cast<int>(value);
        } catch (...) {}
        cout << "Invalid input. Enter a whole number";
        if (minValue != INT_MIN || maxValue != INT_MAX) cout << " between " << minValue << " and " << maxValue;
        cout << ".\n";
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        string s = lowerCopy(readLine(prompt));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        cout << "Please enter Y or N.\n";
    }
}

bool validDate(const string& s) {
    if (!regex_match(s, regex("[0-9]{4}-[0-9]{2}-[0-9]{2}"))) return false;
    int y = stoi(s.substr(0, 4)), m = stoi(s.substr(5, 2)), d = stoi(s.substr(8, 2));
    if (m < 1 || m > 12) return false;
    const int days[] = {31, (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return d >= 1 && d <= days[m - 1];
}

bool validTime(const string& s) {
    if (!regex_match(s, regex("[0-9]{2}:[0-9]{2}"))) return false;
    int h = stoi(s.substr(0, 2)), m = stoi(s.substr(3, 2));
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

string currentDateTime() {
    time_t t = time(nullptr);
    char buffer[20];
    strftime(buffer, sizeof buffer, "%Y-%m-%d %H:%M", localtime(&t));
    return buffer;
}

string readRequired(const string& prompt) {
    string s;
    while ((s = readLine(prompt)).empty()) cout << "This field is required.\n";
    return s;
}
