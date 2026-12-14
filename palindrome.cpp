#include "palindrome.h"
#include "string_utils.h"

bool isPalindrome(const string& text) {
    string cleaned = "";
    
    for (int i = 0; i < (int)text.length(); i++) {
        if (isLetter(text[i])) {
            cleaned += toLower(text[i]);
        }
    }
    
    int left = 0, right = (int)cleaned.length() - 1;
    while (left < right) {
        if (cleaned[left] != cleaned[right]) return false;
        left++;
        right--;
    }
    
    return true;
}