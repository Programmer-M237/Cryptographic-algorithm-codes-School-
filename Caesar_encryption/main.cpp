#include <iostream>

using namespace std;

string encrypt(string plain_text, int key) {
    for(int i = 0; i < plain_text.length(); i++) {
        char ch = plain_text[i];
        if(ch >= 65 && ch <= 90) {
            char predict_cipher_ch = char(int(plain_text[i] + key));
            if(predict_cipher_ch > 90) {
                plain_text[i] = predict_cipher_ch - 26;
            } else {
                plain_text[i] = predict_cipher_ch;
            }
        } else if(ch >=97 && ch <=122) {
            char predict_cipher_ch = char(int(plain_text[i] + key));
            if(predict_cipher_ch > 122) {
                plain_text[i] = predict_cipher_ch - 26;
            } else {
                plain_text[i] = predict_cipher_ch;
            }
        }
    }
    return plain_text;
}

string decrypt(string cipher_text, int key) {
    for(int i = 0; i < cipher_text.length(); i++) {
        char ch = cipher_text[i];
        if(ch >= 65 && ch <= 90) {
            char predict_plain_ch = char(int(cipher_text[i] - key));
            if(predict_plain_ch < 65) {
                cipher_text[i] = predict_plain_ch + 26;
            } else {
                cipher_text[i] = predict_plain_ch;
            }
        } else if(ch >=97 && ch <=122) {
            char predict_plain_ch = char(int(cipher_text[i] - key));
            if(predict_plain_ch < 97) {
                cipher_text[i] = predict_plain_ch + 26;
            } else {
                cipher_text[i] = predict_plain_ch;
            }
        }
        else {
            cipher_text[i] = cipher_text[i];
        }
    }
    return cipher_text;
}

int main()
{
    string text;
    int choice;
    bool exit = false;
    int key;
    while (exit == false) {
        cout << "_______________________________________________________" << endl;
        cout << "Welcome to Caesar's Encryption script" << endl << "Choose:" << endl;
        cout << "1: Encryption" << endl << "2: Decryption" << endl << "3: Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
        case 1:
            cout << "Enter the plaintext: ";
            getline(cin, text);
            cout << "Enter the shifting key value: ";
            cin >> key;
            cout << "Ciphertext: " << encrypt(text, key) << endl;
            cout << "_______________________________________________________" << endl;
            break;
        case 2:
            cout << "Enter the ciphertext: ";
            getline(cin, text);
            cout << "Enter the shifting key value: ";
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
