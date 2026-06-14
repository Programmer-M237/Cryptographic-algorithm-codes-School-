#include <iostream>
#include <cmath>
#include <vector>
#include <climits>

using namespace std;

vector<int> alphabetical_order_list(string key) {
    int smallest; // Store the smallest value
    int idx; // Store the index of the smallest value
    int k_len = key.length();
    vector<int> num_order(k_len);
    for(int i = 0; i < key.length(); i++) {
        smallest = INT_MAX;
        for(int j = 0; j < key.length(); j++) {
            if (key[j] == '*') {
                continue;
            }
            if (int(key[j]) < smallest) {
                smallest = int(key[j]);
                idx = j;
            }
        }
        key[idx] = '*'; // Set the value of the smallest to -1 to indicate that it has already been used
        num_order[idx] = i; //
    }
    return num_order;
}

vector<vector<char>> distribute_characters_in_table(string text, int num_col, int num_row) {
    int text_idx = 0;
    vector<vector<char>> columnar_table(num_row, vector<char>(num_col));
    for(int i = 0; i < num_row; i++) {
        for(int j = 0; j < num_col; j++) {
            if(text_idx >= text.length()) {
                columnar_table[i][j] = 'X';
            }
            else {
                columnar_table[i][j] = text[text_idx];
            }
            text_idx++;
        }
    }
    return columnar_table;
}

vector<vector<char>> transpose_characters_in_table(vector<vector<char>> table, int num_col, int num_row) {
    vector<vector<char>> t_table(num_col, vector<char>(num_row));
    for(int i = 0; i < num_col; i++) {
        for(int j = 0; j < num_row; j++) {
            t_table[i][j] = table[j][i];
        }
    }
    return t_table;
}

vector<vector<char>> mix_unmix_table(vector<vector<char>> t_table, vector<int> mixing_order, int num_col, int num_row, int type = 0) {
    vector<vector<char>> resultant(num_col, vector<char>(num_row)); // This is a transposed table hence exchanging num_row and num_col
    int idx;
    for(int i = 0; i < num_col; i++) {
        idx = mixing_order[i];
        if (type == 0) { // mix
            resultant[idx] = t_table[i];
        } else { // (type == 1) unmix
            resultant[i] = t_table[idx];
        }
    }
    return resultant;
}

string get_ciphertext_from_mixed_transposed_columnar_table(vector<vector<char>> m_t_c_table, int num_col, int num_row, int type = 0) {
    string resultant = "";
    if (type == 0) { // for a transposed columnar table
        for(int i = 0; i < num_col; i++) {
            for(int j = 0; j < num_row; j++) {
                resultant += m_t_c_table[i][j];
            }
        }
    } else { // for a untransposed columnar table
        for(int i = 0; i < num_row; i++) {
            for(int j = 0; j < num_col; j++) {
                resultant += m_t_c_table[i][j];
            }
        }
    }

    return resultant;
}

string encrypt(string plain_text, string key) {
    // Get the key alphabetical order of the key string
    vector<int> key_alpha_order = alphabetical_order_list(key);

    // Calculate row and column of the table
    int num_col = key.length();
    int num_row = ceil((double)plain_text.length() / (double)key.length());

    // Make columnar table
    vector<vector<char>> columnar_table(num_row, vector<char>(num_col));
    columnar_table = distribute_characters_in_table(plain_text, num_col, num_row);

    // Transpose columnar table
    vector<vector<char>> t_columnar_table(num_col, vector<char>(num_row));
    t_columnar_table = transpose_characters_in_table(columnar_table, num_col, num_row);

    // Mix transposed columnar table according key alphabetical order
    vector<vector<char>> m_columnar_table(num_row, vector<char>(num_col));
    m_columnar_table = mix_unmix_table(t_columnar_table, key_alpha_order, num_col, num_row);

    // Get ciphertext
    string ciphertext = get_ciphertext_from_mixed_transposed_columnar_table(m_columnar_table, num_col, num_row);

    return ciphertext;
}

string decrypt(string ciphertext, string key) {
    // Get the key alphabetical order of the key string
    vector<int> key_alpha_order = alphabetical_order_list(key);

    // Calculate row and column of the table
    int num_col = key.length();
    int num_row = ceil((double)ciphertext.length() / (double)key.length());

    // Make columnar table
    vector<vector<char>> t_m_columnar_table(num_row, vector<char>(num_col));
    t_m_columnar_table = distribute_characters_in_table(ciphertext, num_row, num_col);

    // Unmix the columnar table
    vector<vector<char>> t_columnar_table(num_row, vector<char>(num_col));
    t_columnar_table = mix_unmix_table(t_m_columnar_table, key_alpha_order, num_col, num_row, 1); // 1 for the mix_unmix function to unmix

    // Untranspose the transposed columnar table
    vector<vector<char>> columnar_table(num_col, vector<char>(num_row));
    columnar_table = transpose_characters_in_table(t_columnar_table, num_row, num_col);

    // Get plaintext
    string plaintext = get_ciphertext_from_mixed_transposed_columnar_table(columnar_table, num_col, num_row, 1); // type = 1 for an untransposed columnar table

    // Remove trailing X left from encryption
    string copy_plaintext = plaintext;
    for (int i = plaintext.length() - 1; i >= 0; i--) {
        if (plaintext[i] == 'X') {
            copy_plaintext.erase(i, 1);
        } else {
            break; // stop here
        }
    }
    plaintext = copy_plaintext;

    return plaintext;
}

int main()
{
    string text;
    int choice;
    bool exit = false;
    string key;
    while (exit == false) {
        cout << "_______________________________________________________" << endl;
        cout << "Welcome to Columnar Matrix Encryption/Decryption script" << endl << "Choose:" << endl;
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
