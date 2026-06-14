#include <iostream>
#include <cctype>

using namespace std;

char corresponding_0_to_25_index(char ch) {
    if (ch >= 65 && ch <= 90) {
        ch = int(ch) - 65;
    }
    else if (ch >= 97 && ch <= 122) {
        ch = ch - 97;
    }
    return ch;
}

string encrypt(string plain_text, string key) {
    int k_index = 0;
    int case_state; // This stores whether a letter is in uppercase or lowercase. This will be used
    for(int i = 0; i < plain_text.length(); i++) { // later to convert the calculated letter by to it normal case
        char ch = plain_text[i];
        if (!isalpha(ch)) {
            continue;
        }
        if (islower(ch)) {
            case_state = 0;
        }
        else if (isupper(ch)) {
            case_state = 1;
        }
        ch = corresponding_0_to_25_index(ch);
        char k_ch_eq = key[k_index];
        k_ch_eq = corresponding_0_to_25_index(k_ch_eq);
        plain_text[i] = (ch + k_ch_eq) % 26;

        if (case_state == 0) {
            plain_text[i] += 97;
        }
        else if (case_state == 1) {
            plain_text[i] += 65;
        }

        // making the key string's characters get incremented by 1 and
        // making sure that it circles as it goes through all characters of the string
        k_index++;
        if (k_index == key.length()) {
            k_index = 0;
        }
    }
    return plain_text;
}

string decrypt(string ciphertext, string key) {
    int k_index = 0;
    int case_state;
    for(int i = 0; i < ciphertext.length(); i++) {
        char ch = ciphertext[i];
        if (!isalpha(ch)) {
            continue;
        }
        if (islower(ch)) {
            case_state = 0;
        }
        else if (isupper(ch)) {
            case_state = 1;
        }
        ch = corresponding_0_to_25_index(ch);
        char k_ch_eq = key[k_index];
        k_ch_eq = corresponding_0_to_25_index(k_ch_eq);
        ciphertext[i] = (ch - k_ch_eq + 26) % 26;

        if (case_state == 0) {
            ciphertext[i] += 97;
        }
        else if (case_state == 1) {
            ciphertext[i] += 65;
        }

        // making the key string's characters get incremented by 1 and
        // making sure that it circles as it goes through all characters of the string
        k_index++;
        if (k_index == key.length()) {
            k_index = 0;
        }
    }
    return ciphertext;
}

int main()
{
    string text;
    int choice;
    bool exit = false;
    string key;
    while (exit == false) {
        cout << "_______________________________________________________" << endl;
        cout << "Welcome to Vingenere's Encryption/Decryption script" << endl << "Choose:" << endl;
        cout << "1: Encryption" << endl << "2: Decryption" << endl << "3: Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
        case 1:
            cout << "Enter the plaintext: ";
            getline(cin, text);
            cout << "Enter the key string: ";
            cin >> key;
            cout << "Ciphertext: " << encrypt(text, key) << endl;
            cout << "_______________________________________________________" << endl;
            break;
        case 2:
            cout << "Enter the ciphertext: ";
            getline(cin, text);
            cout << "Enter the key string: ";
            cin >> key;
            cout << "Plaintext: " << decrypt(text, key) << endl;
            cout << "_______________________________________________________" << endl;
            break;
        case 3:
            cout << "Exiting..." << endl << "Hope your encryption/decryption was nice :)" << endl;
            return 0;
        default:
            cout << "Invalid choice" << endl << "Please try again!" << endl;
            break;
        }
        system("pause");
        system("cls");
    }
    return 0;
}
