#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <limits>
using namespace std;

const string USER_FILE = "users.txt";

unsigned long simpleHash(const string& str) {
    unsigned long hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + (unsigned char)c;

    }
    return hash;
}
unordered_map<string, unsigned long> loadUsers() {
    unordered_map<string, unsigned long> users;
    ifstream inFile(USER_FILE);
    string line;

    while (getline(inFile, line)) {
        stringstream ss(line);
        string username, hashStr;
        if (getline(ss, username, ',') && getline(ss, hashStr)) {
            users[username] = stoul(hashStr);
        }
    }
    inFile.close();
    return users;
}

void saveUser(const string& username, unsigned long hashedPassword) {
    ofstream outFile(USER_FILE, ios::app);
    outFile << username << "," << hashedPassword << "\n";
    outFile.close();
}

bool isValidUsername(const string& username) {
    if (username.length() < 3) return false;
    for (char c : username) {
        if (!isalnum((unsigned char)c) && c != '_') return false;
    }
    return true;
}

bool isValidPassword(const string& password) {
    return password.length() >= 6;
}

void registerUser() {
    auto users = loadUsers();
    string username, password, confirmPassword;

    cout << "\n--- REGISTRATION ---\n";

    while (true) {
        cout << "Choose a username (min 3 chars, letters/numbers/underscore): ";
        cin >> username;

        if (!isValidUsername(username)) {
            cout << "Invalid username format. Try again.\n";
            continue;
        }
        if (users.find(username) != users.end()) {
            cout << "Username already exists. Please choose another.\n";
            continue;
        }
        break;
    }

    while (true) {
        cout << "Choose a password (min 6 characters): ";
        cin >> password;
        if (!isValidPassword(password)) {
            cout << "Password too short. Try again.\n";
            continue;
        }

        cout << "Confirm password: ";
        cin >> confirmPassword;
        if (password != confirmPassword) {
            cout << "Passwords do not match. Try again.\n";
            continue;
        }
        break;
    }

    unsigned long hashedPassword = simpleHash(password);
    saveUser(username, hashedPassword);

    cout << "\n✅ Registration successful! You can now log in.\n";
}

void loginUser() {
    auto users = loadUsers();
    string username, password;

    cout << "\n--- LOGIN ---\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    auto it = users.find(username);
    if (it == users.end()) {
        cout << "\n❌ No account found with that username.\n";
        return;
    }

    unsigned long hashedInput = simpleHash(password);
    if (hashedInput == it->second) {
        cout << "\n✅ Login successful! Welcome, " << username << ".\n";
    }
    else {
        cout << "\n❌ Incorrect password. Login failed.\n";
    }
}

void showMenu() {
    cout << "\n===== LOGIN & REGISTRATION SYSTEM =====\n";
    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "3. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    int choice;

    do {
        showMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number (1-3): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
        case 1: registerUser(); break;
        case 2: loginUser(); break;
        case 3: cout << "\nGoodbye!\n"; break;
        default: cout << "Invalid choice. Please select 1-3.\n";
        }

    } while (choice != 3);

    return 0;
}