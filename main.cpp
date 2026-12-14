#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "string_utils.h"
#include "search.h"
#include "palindrome.h"

using namespace std;

int main() {
    string text = "";
    vector<string> words;
    int choice;
    
    while (true) {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Ввод текста" << endl;
        cout << "2. Редактирование текста" << endl;
        cout << "3. Выборка слов" << endl;
        cout << "4. Преобразование слов" << endl;
        cout << "5. Поиск подстроки" << endl;
        cout << "6. Проверка палиндрома" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";
        cin >> choice;
        cin.ignore();
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                cout << "1 - с клавиатуры, 2 - из файла: ";
                int inputType;
                cin >> inputType;
                cin.ignore();
                
                if (inputType == 1) {
                    text = readFromKeyboard();
                } else {
                    cout << "Имя файла: ";
                    string filename;
                    getline(cin, filename);
                    text = readFromFile(filename);
                }
                
                words = splitToWords(text);
                cout << "Текст загружен. Слов: " << words.size() << endl;
                break;
            }
            case 2: {
                if (text.empty()) {
                    cout << "Сначала введите текст!" << endl;
                    break;
                }
                text = removeExtraSpaces(text);
                text = removeExtraPunctuation(text);
                text = fixCase(text);
                words = splitToWords(text);
                cout << "Текст отредактирован:" << endl;
                cout << text << endl;
                break;
            }
            case 3: {
                if (words.empty()) {
                    cout << "Сначала введите текст!" << endl;
                    break;
                }
                cout << "1 - обратный порядок" << endl;
                cout << "2 - алфавитный порядок" << endl;
                cout << "3 - без цифр" << endl;
                cout << "4 - с одинаковыми буквами" << endl;
                cout << "5 - первая буква повторяется" << endl;
                cout << "6 - группировка" << endl;
                cout << "Выбор: ";
                int subChoice;
                cin >> subChoice;
                
                if (subChoice == 1) printWordsReverse(words);
                else if (subChoice == 2) printWordsAlphabet(words);
                else if (subChoice == 3) printWordsNoDigits(words);
                else if (subChoice == 4) printWordsWithDuplicateLetters(words);
                else if (subChoice == 5) printWordsWithFirstLetterRepeated(words);
                else if (subChoice == 6) printWordsGrouped(words);
                break;
            }
            case 4: {
                if (words.empty()) {
                    cout << "Сначала введите текст!" << endl;
                    break;
                }
                cout << "1 - первая буква прописная" << endl;
                cout << "2 - длины слов" << endl;
                cout << "3 - удалить символы" << endl;
                cout << "4 - цифры на буквы" << endl;
                cout << "5 - цифры в конец" << endl;
                cout << "6 - вертикально" << endl;
                cout << "7 - в колонках" << endl;
                cout << "Выбор: ";
                int subChoice;
                cin >> subChoice;
                
                if (subChoice == 1) {
                    capitalizeFirstLetter(words);
                    cout << "Готово" << endl;
                } else if (subChoice == 2) {
                    printWordLengths(words);
                } else if (subChoice == 3) {
                    cout << "Символы для удаления: ";
                    string chars;
                    getline(cin, chars);
                    deleteCharsFromWords(words, chars);
                    cout << "Готово" << endl;
                } else if (subChoice == 4) {
                    replaceDigitsWithLetters(words);
                    cout << "Готово" << endl;
                } else if (subChoice == 5) {
                    moveDigitsToEnd(words);
                    cout << "Готово" << endl;
                } else if (subChoice == 6) {
                    printWordsVertical(words);
                } else if (subChoice == 7) {
                    printWordsInColumns(words);
                }
                break;
            }
            case 5: {
                if (text.empty()) {
                    cout << "Сначала введите текст!" << endl;
                    break;
                }
                cout << "Введите подстроку: ";
                string pattern;
                getline(cin, pattern);
                
                auto t1 = chrono::steady_clock::now();
                vector<int> pos1 = linearSearch(text, pattern);
                auto t2 = chrono::steady_clock::now();
                auto us1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                
                t1 = chrono::steady_clock::now();
                vector<int> pos2 = kmpSearch(text, pattern);
                t2 = chrono::steady_clock::now();
                auto us2 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                
                t1 = chrono::steady_clock::now();
                vector<int> pos3 = boyerMooreSearch(text, pattern);
                t2 = chrono::steady_clock::now();
                auto us3 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                
                cout << "Линейный: " << us1 << " мкс, позиции: ";
                for (int p : pos1) cout << p << " ";
                cout << endl;
                
                cout << "КМП: " << us2 << " мкс, позиции: ";
                for (int p : pos2) cout << p << " ";
                cout << endl;
                
                cout << "Бойер-Мур: " << us3 << " мкс, позиции: ";
                for (int p : pos3) cout << p << " ";
                cout << endl;
                break;
            }
            case 6: {
                if (text.empty()) {
                    cout << "Сначала введите текст!" << endl;
                    break;
                }
                if (isPalindrome(text)) {
                    cout << "Это палиндром!" << endl;
                } else {
                    cout << "Не палиндром" << endl;
                }
                break;
            }
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
    
    cout << "Программа завершена." << endl;
    return 0;
}