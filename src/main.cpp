#include <iostream>
#include <filesystem>
#include <string>
#include <fstream>
#include <unordered_map>
#include "index.h"

using namespace std;
using namespace std::filesystem;

int main() {
    
    InvertedIndex index; 

    unordered_map<int, string> file_map;

    path directorypath = "data";

    if (!exists(directorypath)) {
        cout << "specified path doesn't exist\n";
        return 1;
    }

    int i = 0;

    for (auto& entry : directory_iterator(directorypath)) {

        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
            continue;

        string name = entry.path().filename().string();

        int doc_id = i;

        file_map[doc_id] = name;

        ifstream thisfile(entry.path());

        if (!thisfile.is_open()) {
            cout << "failed to open file\n";
            continue;
        }

        string myText;
        string content = "";

        while (getline(thisfile, myText)) {
            content += myText + " ";
        }

        index.addDocument(doc_id, content);

        i++;
    }

	char response;

cout << "do you want to search a word: y/n\n";
cin >> response;

if (response == 'y') {

    string searchW;
    cout << "enter your word:\n";
    cin >> searchW;

    vector<int> mappings = index.returnWord(searchW);

    if (mappings.empty()) {
        cout << "word not found in any of the documents\n";
        return 0;
    } 
    else {
        cout << "the word was found in: ";

        for (int id : mappings) {
            auto it = file_map.find(id);
            if (it != file_map.end()) {
                cout << it->second << " ";
            }
        }
        cout << endl;
    }
}
}