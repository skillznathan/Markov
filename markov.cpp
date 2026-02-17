#include "markov.h"
#include <sstream>

// Function 1: Read words from file
int readWordsFromFile(std::string filename, std::string words[], int maxWords) {
    std::ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return 0;
    }
    
    std::string word;
    int count = 0;
    while (inputFile >> word && count < maxWords) {
        words[count] = word;
        count++;
    }
    inputFile.close();
    return count;
}

// Function 6: Helper to join words
std::string joinWords(std::string words[], int start, int end) {
    std::string result = "";
    for (int i = start; i <= end; ++i) {
        result += words[i];
        if (i < end) result += " ";
    }
    return result;
}

// Function 2: Build Markov Chain
int buildMarkovChain(std::string words[], int wordCount, int order, 
                     std::string prefixes[], std::string suffixes[], int maxChainSize) {
    int chainSize = 0;
    for (int i = 0; i < wordCount - order && chainSize < maxChainSize; ++i) {
        prefixes[chainSize] = joinWords(words, i, i + order - 1);
        suffixes[chainSize] = words[i + order];
        chainSize++;
    }
    return chainSize;
}

// Function 3: Get random suffix based on prefix
std::string getRandomSuffix(std::string prefixes[], std::string suffixes[], 
                            int chainSize, std::string currentPrefix) {
    std::vector<int> matches;
    for (int i = 0; i < chainSize; ++i) {
        if (prefixes[i] == currentPrefix) {
            matches.push_back(i);
        }
    }
    
    if (matches.empty()) return "";
    
    int randomIndex = matches[rand() % matches.size()];
    return suffixes[randomIndex];
}

// Function 4: Get random starting prefix
std::string getRandomPrefix(std::string prefixes[], int chainSize) {
    if (chainSize == 0) return "";
    return prefixes[rand() % chainSize];
}

// Function 5: Generate text
std::string generateText(std::string prefixes[], std::string suffixes[], 
                         int chainSize, int order, int numWords) {
    if (chainSize == 0) return "";
    
    std::string currentPrefix = getRandomPrefix(prefixes, chainSize);
    std::string output = currentPrefix;
    int wordsGenerated = order;
    
    while (wordsGenerated < numWords) {
        std::string nextWord = getRandomSuffix(prefixes, suffixes, chainSize, currentPrefix);
        if (nextWord == "") break;
        
        output += " " + nextWord;
        wordsGenerated++;
        
        // Update prefix for next step
        std::stringstream ss(currentPrefix);
        std::string word, firstWord;
        ss >> firstWord; // Get first word of current prefix
        
        // New prefix is (currentPrefix - firstWord) + nextWord
        // Simplest way is to parse currentPrefix and rebuild
        std::string restOfPrefix = "";
        if (order > 1) {
            // This is a simplified approach to updating order 2+ prefixes
            // In a real implementation, you'd manage the sliding window better.
            // For this project, constructing from the last 'order' words is robust.
            // Let's assume the currentPrefix is built correctly.
            // For brevity, we re-find the word sequence (less efficient but works).
            
            // Re-update currentPrefix logic:
            std::string tempWords[100]; // temporary
            std::stringstream ss2(currentPrefix);
            int i = 0;
            while(ss2 >> tempWords[i]) i++;
            // New prefix: last (order-1) words of old prefix + nextWord
            currentPrefix = "";
            for(int j=1; j<order; j++) currentPrefix += tempWords[j] + " ";
            currentPrefix += nextWord;
        } else {
            currentPrefix = nextWord;
        }
    }
    
    return output;
}