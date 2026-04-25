#include "token.h"
#include <cctype>

using namespace std;


vector<string> tokenizer(const string& text) {

    vector<string> words;
    string currentWord;
    
    for (unsigned char c : text) {
        if (!ispunct(c) && !isspace(c)) {
            currentWord += tolower(c);  
        } 
        else if (!currentWord.empty()) {
            words.push_back(currentWord);
            currentWord.clear();
        }
    }

    if (!currentWord.empty()) {
        words.push_back(currentWord);
    }

    return words;
}