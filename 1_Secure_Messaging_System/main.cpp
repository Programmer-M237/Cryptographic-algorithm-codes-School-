#include <iostream>
#include <bitset>
#include <string>

using namespace std;

const string BASE64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

string base64Encode(const string& input) {
    string result = "";
    int val = 0, bits = -6;

    for (unsigned char c : input) {
        val = (val << 8) + c;
        bits += 8;
        while (bits >= 0) {
            result += BASE64_CHARS[(val >> bits) & 0x3F];
            bits -= 6;
        }
    }
    if (bits > -6) result += BASE64_CHARS[((val << 8) >> (bits + 8)) & 0x3F];
    while (result.size() % 4) result += '=';
    return result;
}

string base64Decode(const string& input) {
    string result = "";
    int val = 0, bits = -8;

    for (unsigned char c : input) {
        if (c == '=') break;
        int idx = BASE64_CHARS.find(c);
        if (idx == (int)string::npos) continue;
        val = (val << 6) + idx;
        bits += 6;
        if (bits >= 0) {
            result += (char)((val >> bits) & 0xFF);
            bits -= 8;
        }
    }
    return result;
}

string xorEncryption(string text, char key) {
    string text_bits = "";
    for (char c : text) {
        text_bits += bitset<8>(c).to_string();  // each char → 8 bits
    }
    string key_bits = bitset<8>(key).to_string();
    string result_bits;
    string result;

    for(int i = 0; i < text_bits.length(); i++) {
        result_bits += (char)('0' + ((text_bits[i] - '0') ^ (key_bits[i % key_bits.size()] - '0')));
    }

    for(int i = 0; i < result_bits.length(); i += 8) {
        result += (char)bitset<8>(result_bits.substr(i, 8)).to_ulong();
    }
    return base64Encode(result);;
}

string xorDecryption(string cipher, char key) {
    string raw = base64Decode(cipher);  // decode first
    string cipher_bits = "";
    for (char c : raw) {                // iterate raw, not cipher
        cipher_bits += bitset<8>(c).to_string();
    }

    string key_bits = bitset<8>(key).to_string();
    string result_bits = "";

    for (int i = 0; i < cipher_bits.length(); i++) {
        result_bits += (char)('0' + ((cipher_bits[i] - '0') ^ (key_bits[i % key_bits.size()] - '0')));
    }

    string result = "";
    for (int i = 0; i < result_bits.length(); i += 8) {
        result += (char)bitset<8>(result_bits.substr(i, 8)).to_ulong();
    }
    return result;
}


int main()
{
    string text;
    int choice;
    bool exit = false;
    char key;
    string key1;
    string cipher;
    string plain;
    while (exit == false) {
        cout << "_______________________________________________________" << endl;
        cout << "Welcome to Secure Messaging System" << endl << "Choice:" << endl;;
        cout << "1: XOR" << endl << "2: Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        switch(choice) {
            case 1:
                cout << "Enter the plaintext: ";
                getline(cin, text);
                cout << "Enter the key value: ";
                cin >> key;
                cipher = xorEncryption(text, key);
                cout << "Ciphertext: " << cipher << endl;
                plain = xorDecryption(cipher, key);
                cout << plain << " = " << text << ", so XOR functions." << endl;
                break;
            case 2:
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
