#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;
double add(double num1, double num2) {
    return num1 + num2;
}
double subtract(double num1, double num2) {
    return num1 - num2;
}
double multiply(double num1, double num2) {
    return num1 * num2;
}
bool divide(double num1, double num2, double &result) {
    if (num2 == 0) {
        return false;
    }
    result = num1 / num2;
    return true;
}
double readNumber(const string &prompt) {
    double value;
    cout << prompt << endl;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: " << endl;
    }
    return value;
}
void saveToHistory(double x, char symbol, double y, double result) {
    ofstream f("history.txt", ios::app);
    f << x << symbol << y << "=" << result << endl;
}
void showHistory() {
    ifstream o("history.txt");
    string line;
    if (!o) {
        cout << "No history yet." << endl;
        return;
    }
    cout << "\n--- Calculation History ---" << endl;
    bool empty = true;
    while (getline(o, line)) {
        cout << line << endl;
        empty = false;
    }
    if (empty) {
        cout << "No history yet." << endl;
    }
}
int main() {
    cout << "=======================================" << endl;
    cout << "              C++ CALCULATOR           " << endl;
    cout << "=======================================" << endl;
    int op = 0;
    double x = 0, y = 0, result = 0;
    string s[] = {"1. Addition", "2. Subtraction", "3. Multiplication",
                  "4. Division", "5. Show History", "6. Exit"};
    do {
        cout << "\nList of Operations -->\n";
        for (int i = 0; i < 6; i++) {
            cout << s[i] << endl;
        }
        cout << "Choose the serial number of operation you want to perform: " << endl;
        if (!(cin >> op)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 6." << endl;
            op = 0;
            continue;
        }
        if (op >= 1 && op <= 4) {
            x = readNumber("Enter first number: ");
            y = readNumber("Enter second number: ");
        }
        switch (op) {
            case 1:
                result = add(x, y);
                cout << "Sum of both numbers is: " << result << "\n";
                saveToHistory(x, '+', y, result);
                break;
            case 2:
                result = subtract(x, y);
                cout << "Difference of both numbers is: " << result << "\n";
                saveToHistory(x, '-', y, result);
                break;
            case 3:
                result = multiply(x, y);
                cout << "Product of both numbers is: " << result << "\n";
                saveToHistory(x, '*', y, result);
                break;
            case 4:
                if (divide(x, y, result)) {
                    cout << "Division of both numbers is: " << result << "\n";
                    saveToHistory(x, '/', y, result);
                } else {
                    cout << "Division by 0 is invalid." << endl;
                }
                break;
            case 5:
                showHistory();
                break;
            case 6:
                cout << "Exiting from calculator." << endl;
                cout << "---------------------------------------" << endl;
                break;
            default:
                cout << "Invalid number. Please enter a number between 1 and 6 as your choice." << endl;
                break;
        }
    } while (op != 6);
    return 0;
}
