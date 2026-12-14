#include "string_utils.h"
#include <iostream>
#include <fstream>

using namespace std;

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isPunctuation(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':' || c == '-' || c == '\'' || c == '"';
}

bool isSpace(char c) {
    return c == ' ' || c == '\t';
}

char toLower(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

char toUpper(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}

string readFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла!" << endl;
        return "";
    }
    string text = "";
    char c;
    while (file.get(c)) {
        text += c;
    }
    file.close();
    return text;
}

string readFromKeyboard() {
    cout << "Введите текст (заканчивается точкой): ";
    string text;
    getline(cin, text);
    return text;
}

vector<string> splitToWords(const string& text) {
    vector<string> words;
    string currentWord = "";
    
    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if (isLetter(c) || isDigit(c)) {
            currentWord += c;
        } else {
            if (currentWord.length() > 0) {
                words.push_back(currentWord);
                currentWord = "";
            }
        }
    }
    if (currentWord.length() > 0) {
        words.push_back(currentWord);
    }
    
    return words;
}

string removeExtraSpaces(const string& text) {
    string result = "";
    bool lastWasSpace = false;
    
    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if (isSpace(c)) {
            if (!lastWasSpace && result.length() > 0) {
                result += ' ';
                lastWasSpace = true;
            }
        } else {
            result += c;
            lastWasSpace = false;
        }
    }
    
    if (result.length() > 0 && result[result.length() - 1] == ' ') {
        result = result.substr(0, result.length() - 1);
    }
    
    return result;
}

string removeExtraPunctuation(const string& text) {
    string result = "";
    char lastChar = 0;
    bool lastWasPunct = false;
    
    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if (isPunctuation(c)) {
            if (!lastWasPunct || (lastChar == '.' && c == '.')) {
                result += c;
                lastWasPunct = true;
            }
        } else {
            result += c;
            lastWasPunct = false;
        }
        lastChar = c;
    }
    
    return result;
}

string fixCase(const string& text) {
    string result = "";
    bool newWord = true;
    
    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if (isSpace(c) || isPunctuation(c)) {
            result += c;
            newWord = true;
        } else {
            if (newWord && isLetter(c)) {
                result += toUpper(toLower(c));
                newWord = false;
            } else if (isLetter(c)) {
                result += toLower(c);
            } else {
                result += c;
            }
        }
    }
    
    return result;
}

void printWordsReverse(const vector<string>& words) {
    cout << "Слова в обратном порядке:" << endl;
    for (int i = (int)words.size() - 1; i >= 0; i--) {
        cout << words[i] << " ";
    }
    cout << endl;
}

void printWordsAlphabet(const vector<string>& words) {
    vector<string> sorted = words;
    for (int i = 0; i < (int)sorted.size() - 1; i++) {
        for (int j = 0; j < (int)sorted.size() - i - 1; j++) {
            if (sorted[j] > sorted[j + 1]) {
                string temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    cout << "Слова в алфавитном порядке:" << endl;
    for (int i = 0; i < (int)sorted.size(); i++) {
        cout << sorted[i] << " ";
    }
    cout << endl;
}

void printWordsNoDigits(const vector<string>& words) {
    cout << "Слова без цифр:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isDigit(words[i][j])) {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) cout << words[i] << " ";
    }
    cout << endl;
}

void printWordsWithDuplicateLetters(const vector<string>& words) {
    cout << "Слова с одинаковыми буквами:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasDuplicate = false;
        for (int j = 0; j < (int)words[i].length() && !hasDuplicate; j++) {
            for (int k = j + 1; k < (int)words[i].length(); k++) {
                if (toLower(words[i][j]) == toLower(words[i][k])) {
                    hasDuplicate = true;
                    break;
                }
            }
        }
        if (hasDuplicate) cout << words[i] << " ";
    }
    cout << endl;
}

void printWordsWithFirstLetterRepeated(const vector<string>& words) {
    cout << "Слова, где первая буква встречается ещё раз:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        if (words[i].length() < 2) continue;
        char first = toLower(words[i][0]);
        bool found = false;
        for (int j = 1; j < (int)words[i].length(); j++) {
            if (toLower(words[i][j]) == first) {
                found = true;
                break;
            }
        }
        if (found) cout << words[i] << " ";
    }
    cout << endl;
}

void printWordsGrouped(const vector<string>& words) {
    cout << "Только буквы:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        bool onlyLetters = true;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (!isLetter(words[i][j])) {
                onlyLetters = false;
                break;
            }
        }
        if (onlyLetters) cout << words[i] << " ";
    }
    cout << endl;
    
    cout << "Только цифры:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        bool onlyDigits = true;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (!isDigit(words[i][j])) {
                onlyDigits = false;
                break;
            }
        }
        if (onlyDigits) cout << words[i] << " ";
    }
    cout << endl;
    
    cout << "Буквы и цифры:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasLetter = false, hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isLetter(words[i][j])) hasLetter = true;
            if (isDigit(words[i][j])) hasDigit = true;
        }
        if (hasLetter && hasDigit) cout << words[i] << " ";
    }
    cout << endl;
}

void capitalizeFirstLetter(vector<string>& words) {
    for (int i = 0; i < (int)words.size(); i++) {
        if (words[i].length() > 0 && isLetter(words[i][0])) {
            words[i][0] = toUpper(words[i][0]);
        }
    }
}

void printWordLengths(const vector<string>& words) {
    cout << "Длины слов:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        cout << words[i] << ": " << words[i].length() << endl;
    }
}

void deleteCharsFromWords(vector<string>& words, const string& charsToDelete) {
    for (int i = 0; i < (int)words.size(); i++) {
        string newWord = "";
        for (int j = 0; j < (int)words[i].length(); j++) {
            bool shouldDelete = false;
            for (int k = 0; k < (int)charsToDelete.length(); k++) {
                if (words[i][j] == charsToDelete[k]) {
                    shouldDelete = true;
                    break;
                }
            }
            if (!shouldDelete) newWord += words[i][j];
        }
        words[i] = newWord;
    }
}

void replaceDigitsWithLetters(vector<string>& words) {
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isDigit(words[i][j])) {
                int digit = words[i][j] - '0';
                if (digit >= 1 && digit <= 9) {
                    words[i][j] = 'a' + digit - 1;
                }
            }
        }
    }
}

void moveDigitsToEnd(vector<string>& words) {
    for (int i = 0; i < (int)words.size(); i++) {
        string letters = "", digits = "";
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isDigit(words[i][j])) digits += words[i][j];
            else letters += words[i][j];
        }
        words[i] = letters + digits;
    }
}

void printWordsVertical(const vector<string>& words) {
    cout << "Слова вертикально:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++) {
            cout << words[i][j] << endl;
        }
        cout << "---" << endl;
    }
}

void printWordsInColumns(const vector<string>& words) {
    int cols = words.size() > 10 ? 3 : 2;
    int rows = (words.size() + cols - 1) / cols;
    
    int maxWidth = 0;
    for (int i = 0; i < (int)words.size(); i++) {
        if ((int)words[i].length() > maxWidth) maxWidth = words[i].length();
    }
    
    cout << "Слова в " << cols << " колонках:" << endl;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int idx = c * rows + r;
            if (idx < (int)words.size()) {
                string word = words[idx];
                for (int i = (int)word.length(); i < maxWidth; i++) {
                    word = " " + word;
                }
                cout << word << "  ";
            }
        }
        cout << endl;
    }
}