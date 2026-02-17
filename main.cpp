#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "markov.h"

int main() {
    srand(time(0)); // Seed for randomness
    
    std::string filename;
    int order, numWords;
    
    std::cout << "Enter input filename: ";
    std::cin >> filename;
    std::cout << "Enter order (1, 2, or 3): ";
    std::cin >> order;
    std::cout << "Enter number of words to generate: ";
    std::cin >> numWords;
    
    // Allocate large arrays
    const int MAX_WORDS = 100000;
    std::string* words = new std::string[MAX_WORDS];
    std::string* prefixes = new std::string[MAX_WORDS];
    std::string* suffixes = new std::string[MAX_WORDS];
    
    int wordCount = readWordsFromFile(filename, words, MAX_WORDS);
    
    if (wordCount == 0) {
        std::cerr << "Failed to read file or file is empty." << std::endl;
        delete[] words; delete[] prefixes; delete[] suffixes;
        return 1;
    }
    
    int chainSize = buildMarkovChain(words, wordCount, order, prefixes, suffixes, MAX_WORDS);
    
    if (chainSize == 0) {
        std::cerr << "Could not build chain." << std::endl;
        delete[] words; delete[] prefixes; delete[] suffixes;
        return 1;
    }
    
    std::string generated = generateText(prefixes, suffixes, chainSize, order, numWords);
    std::cout << "\nGenerated text:\n" << generated << std::endl;
    
    // Cleanup
    delete[] words;
    delete[] prefixes;
    delete[] suffixes;
    
    return 0;
}