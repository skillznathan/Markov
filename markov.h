#ifndef MARKOV_H
#define MARKOV_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <cstdlib>

// Function 1
int readWordsFromFile(std::string filename, std::string words[], int maxWords);

// Function 2
int buildMarkovChain(std::string words[], int wordCount, int order, 
                     std::string prefixes[], std::string suffixes[], int maxChainSize);

// Function 3
std::string getRandomSuffix(std::string prefixes[], std::string suffixes[], 
                            int chainSize, std::string currentPrefix);

// Function 4
std::string getRandomPrefix(std::string prefixes[], int chainSize);

// Function 5
std::string generateText(std::string prefixes[], std::string suffixes[], 
                         int chainSize, int order, int numWords);

// Function 6
std::string joinWords(std::string words[], int start, int end);

#endif



/*
@skillznathan ➜ /workspaces/Markov (main) $ g++ main.cpp markov.cpp -o markov
@skillznathan ➜ /workspaces/Markov (main) $ ./markov
Enter input filename: alice.txt
Enter order (1, 2, or 3): 2
Enter number of words to generate: 30

Generated text:
unfortunate little Bill had left off staring at the number of executions the Queen never left off quarrelling with the lobsters to the jury, in a confused way, “Prizes! Prizes!”
@skillznathan ➜ /workspaces/Markov (main) $ 
*/