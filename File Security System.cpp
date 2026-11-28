
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <ctime>
using namespace std;

// -------- LOG File Function --------
void writeLog(string operation, string src, string dest, string status)
{ ofstream log("log.txt", ios::app);
time_t now = time(0);
char* dt = ctime(&now);
log << "[" << dt << "] "
<< "Operation: " << operation 
<< " | Source: " << src
<< " | Destination: " << dest
<< " | Status: " << status << endl;
log.close();}

// --- Encryption Function ---
string encryptText(const string &text, int key) {
    string encrypted = "";
    for (int i = 0; i < text.length(); i++) {
        char ch = text[i];
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            encrypted += char((ch - base + key) % 26 + base);
        } else {
            encrypted += ch;
        }
    }
    return encrypted;
}

// --- Decryption Function ---
string decryptText(const string &text, int key) {
    string decrypted = "";
    for (int i = 0; i < text.length(); i++) {
        char ch = text[i];
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            decrypted += char((ch - base - key + 26) % 26 + base);
        } else {
            decrypted += ch;
        }
    }
    return decrypted;
}

// --- Compression (RLE) Function ---
string compressText(const string &text) {
    string compressed = "";
    int n = text.length();
    for (int i = 0; i < n; i++) {
        int count = 1;
        while (i < n - 1 && text[i] == text[i + 1])
        {count++;
        i++;}
        compressed += text[i];
        if (count > 1) 
        {string num = "";
        int temp = count;
        while (temp > 0) {
        num = char((temp % 10) + '0') + num;
        temp /= 10;}
        compressed += num;
        }}
    return compressed;}

// --- Decompression Function ---
string decompressText(const string &text) {
    string decompressed = "";
    int n = text.length();
    for (int i = 0; i < n; i++) {
        char ch = text[i];
        int count = 0;
        while (i + 1 < n && isdigit(text[i + 1])) {
            count = count * 10 + (text[i + 1] - '0');
            i++;
        }
        if (count == 0) count = 1;
        for (int j = 0; j < count; j++)
            decompressed += ch;
    }
    return decompressed;
}

// --- Main ---
int main() {
    int choice, key;
    string inputFileName, outputFileName;

    do {
        cout << "\n=== Text Processor ===\n";
        cout << "1. Encrypt File\n";
        cout << "2. Decrypt File\n";
        cout << "3. Compress File\n";
        cout << "4. Decompress File\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 4) {
            cout << "Enter input file name (with extension): ";
            cin >> inputFileName;
            cout << "Enter output file name (with extension): ";
            cin >> outputFileName;

            ifstream inFile(inputFileName.c_str());
            ofstream outFile(outputFileName.c_str());

            if (!inFile) {
                cout << "Error: Input file not found!\n";
                writeLog("FILE_OPEN", inputFileName, outputFileName,
                         "FAILED (Input file not found)");
                continue;
            }

            if (!outFile) {
                cout << "Error: Cannot create output file!\n";
                writeLog("FILE_CREATE", inputFileName, outputFileName,
                         "FAILED (Output file error)");
                continue;
            }

            if (choice == 1 || choice == 2) {
                cout << "Enter key (1-25): ";
                cin >> key;
            }

            string line;
            while (getline(inFile, line)) {
                if (choice == 1)
                    outFile << encryptText(line, key) << endl;
                else if (choice == 2)
                    outFile << decryptText(line, key) << endl;
                else if (choice == 3)
                    outFile << compressText(line) << endl;
                else
                    outFile << decompressText(line) << endl;
            }

            inFile.close();
            outFile.close();

            string operation;
            if (choice == 1) operation = "ENCRYPT";
            else if (choice == 2) operation = "DECRYPT";
            else if (choice == 3) operation = "COMPRESS";
            else if (choice == 4) operation = "DECOMPRESS";

            writeLog(operation, inputFileName, outputFileName, "SUCCESS");

            cout << "Done! Check " << outputFileName << endl;
        }

    } while (choice != 5);

    return 0;
}

