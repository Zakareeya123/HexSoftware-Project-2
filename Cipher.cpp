#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

// === Cipher Implementations ===

// 1. Caesar Cipher
string caesarCipher(const string &text, int key, bool encrypt) {
    string result = text;
    for (char &c : result) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            int shift = encrypt ? key : -key;
            c = (char)(((c - base + shift + 26) % 26) + base);
        }
    }
    return result;
}

// 2. XOR Cipher
string xorCipher(const string &text, int key) {
    string result = text;
    for (char &c : result)
        c = c ^ key;
    return result;
}

// 3. Atbash Cipher
string atbashCipher(const string &text) {
    string result = text;
    for (char &c : result) {
        if (isupper(c))
            c = 'Z' - (c - 'A');
        else if (islower(c))
            c = 'z' - (c - 'a');
    }
    return result;
}

// 4. Substitution Cipher
string substitutionCipher(const string &text, const string &key, bool encrypt) {
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string result = text;
    for (char &c : result) {
        bool lower = islower(c);
        char upperC = toupper(c);
        size_t pos;
        if (encrypt)
            pos = alphabet.find(upperC);
        else
            pos = key.find(upperC);
        if (pos != string::npos) {
            char newChar = encrypt ? key[pos] : alphabet[pos];
            c = lower ? tolower(newChar) : newChar;
        }
    }
    return result;
}

// 5. Reverse Cipher
string reverseCipher(const string &text) {
    string result = text;
    reverse(result.begin(), result.end());
    return result;
}

// === Utility Functions ===
string readFile(const string &filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error opening input file!\n";
        return "";
    }
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return content;
}

void writeFile(const string &filename, const string &content) {
    ofstream file(filename);
    if (!file) {
        cerr << "Error writing to output file!\n";
        return;
    }
    file << content;
    file.close();
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// === Menu Functions ===
void displayCipherMenu() {
    cout << "=== PICK FROM THE 5 CIPHERS BELOW ===\n";
    cout << "1. Caesar Cipher\n";
    cout << "2. XOR Cipher\n";
    cout << "3. Atbash Cipher\n";
    cout << "4. Substitution Cipher\n";
    cout << "5. Reverse Cipher\n";
    cout << "=====================================\n";
}

int main() {
    bool running = true;

    while (running) {
        clearScreen();
        displayCipherMenu();

        int cipherChoice;
        cout << "Enter cipher choice (1-5): ";
        cin >> cipherChoice;

        cout << "\n1. Encrypt\n2. Decrypt\n";
        int action;
        cout << "Enter option: ";
        cin >> action;
        bool encrypt = (action == 1);

        int key = 0;
        string strKey;
        if (cipherChoice == 1 || cipherChoice == 2) {
            cout << "Enter key (number): ";
            cin >> key;
        } else if (cipherChoice == 4) {
            cout << "Enter substitution key (26 uppercase letters): ";
            cin >> strKey;
        }

        string inputFile, outputFile;
        cout << "Enter input filename: ";
        cin >> inputFile;
        cout << "Enter output filename: ";
        cin >> outputFile;

        string content = readFile(inputFile);
        if (content.empty()) continue;

        string result;
        switch (cipherChoice) {
            case 1: result = caesarCipher(content, key, encrypt); break;
            case 2: result = xorCipher(content, key); break;
            case 3: result = atbashCipher(content); break;
            case 4: result = substitutionCipher(content, strKey, encrypt); break;
            case 5: result = reverseCipher(content); break;
            default: cout << "Invalid cipher choice!\n"; continue;
        }

        writeFile(outputFile, result);
        cout << "\n Successful cipher!\n";

        int again;
        cout << "\n1. Continue with cipher\n2. Exit\n";
        cout << "Enter choice: ";
        cin >> again;

        if (again == 2)
            running = false;
    }

    cout << "\nProgram exited successfully.\n";
    return 0;
}
