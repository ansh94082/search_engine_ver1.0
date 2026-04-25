#include "index.h"
#include "token.h"

#include <unordered_set>

using namespace std;

void InvertedIndex::addDocument(int doc_id, const string& content) {

    vector<string> tokens = tokenizer(content);

    unordered_set<string> seen;

    for (const string& word : tokens) {
        if (seen.insert(word).second) {
            thedat[word].push_back(doc_id);
        }
    }
}

vector<int> InvertedIndex::returnWord(const string& word) {

    auto it = thedat.find(word);

    if (it != thedat.end()) {
        return it->second;
    }

    return {};
}