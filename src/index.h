#pragma once
#include <string>
#include <vector>
#include <unordered_map>

class InvertedIndex {
public:
    void addDocument(int doc_id, const std::string& content);
    std::vector<int> returnWord(const std::string& word);

private:
    std::unordered_map<std::string, std::vector<int>> thedat;
};