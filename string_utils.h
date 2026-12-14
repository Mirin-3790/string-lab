#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>

using namespace std;

// Вспомогательные функции
bool isLetter(char c);
bool isDigit(char c);
bool isPunctuation(char c);
bool isSpace(char c);
char toLower(char c);
char toUpper(char c);

// Ввод
string readFromFile(const string& filename);
string readFromKeyboard();

// Разбиение на слова
vector<string> splitToWords(const string& text);

// Редактирование текста
string removeExtraSpaces(const string& text);
string removeExtraPunctuation(const string& text);
string fixCase(const string& text);

// Выборка слов
void printWordsReverse(const vector<string>& words);
void printWordsAlphabet(const vector<string>& words);
void printWordsNoDigits(const vector<string>& words);
void printWordsWithDuplicateLetters(const vector<string>& words);
void printWordsWithFirstLetterRepeated(const vector<string>& words);
void printWordsGrouped(const vector<string>& words);

// Преобразование слов
void capitalizeFirstLetter(vector<string>& words);
void printWordLengths(const vector<string>& words);
void deleteCharsFromWords(vector<string>& words, const string& charsToDelete);
void replaceDigitsWithLetters(vector<string>& words);
void moveDigitsToEnd(vector<string>& words);
void printWordsVertical(const vector<string>& words);
void printWordsInColumns(const vector<string>& words);

#endif