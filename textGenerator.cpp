/*
 * File: textGenerator.cpp
 * About File: Allows accessing files and generating random text from the files accessed.
 * Course: CS 251
 * Netid: jlliv2
 * Author: John Llivi
*/

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <queue>
#include "myrandom.h"

using namespace std;

void checkFile (ifstream& inFile, string& filename);
void readFile(ifstream& inFile, vector<string>& words);
void findPrefixesToSuffixes(map<vector<string>, vector<string>>& prefixesToSuffixes, vector<string>& words, unsigned int nGrams, unsigned int i);
map<vector<string>, vector<string>> buildMap(vector<string>& words, unsigned int nGrams, string filename);
void printMap(map<vector<string>, vector<string>>& prefixesToSuffixes);
void printPrefixes(const vector<string>& prefixes);
void printSuffixes(const vector<string>& suffixes);
void generateText(map<vector<string>, vector<string>>& prefixesToSuffixes, int maxWords);
void storeStartingPointPrefixes(vector<string> prefixes, vector<string>& wordsGenerated, queue<string>& window, unsigned int currKeyIndex, unsigned int startLocation);
void printGeneratedText(vector<string> wordsGenerated);
char userAppPrompt(map<vector<string>, vector<string>>& prefixesToSuffixes, vector<string>& words, string filename, int nGrams, int maxWords);

int main() {
    char option = 's';
    do {
        cout << "Welcome to the Text Generator." << endl;
        cout << "This program makes random text based on a document." << endl;
        cout << "Input file name?  ";
        string filename;
        cin >> filename;

        ifstream inFile;
        checkFile(inFile, filename); // calls checkFile() to check if file exists 

        vector<string> words; // variable will be used to store all the words found in the given file
        readFile(inFile, words); // calls readFile() which reads each word from inFile and updates vector words

        cout << "Value of N?  ";
        int nGrams; // uninitialized variable for n-grams
        cin >> nGrams;

        while (nGrams <= 1) {
            cout << "N must be > 1, try again:  ";
            cin >> nGrams;
        }

        cout << "Total words you'd like to generate?  ";
        int maxWords;
        cin >> maxWords;

        while (maxWords < nGrams) {
            cout << "Total words must be at least N, try again:  ";
            cin >> maxWords;
        }

        // prompts the user until one of the given options are chosen
        map<vector<string>, vector<string>> prefixesToSuffixes;
        option = userAppPrompt(prefixesToSuffixes, words, filename, nGrams, maxWords);
    } while (option != 'x');

    return 0;
}

// continously prompts the user until they either choose to exit 'x' or start over 's'
// returns the user's option if they decide to exit or start over
char userAppPrompt(map<vector<string>, vector<string>>& prefixesToSuffixes, vector<string>& words, string filename, int nGrams, int maxWords) {
    char option;
    do {
        cout << "Type b-build map, p-print map, g-generate text, s-start over, x-to exit: ";
        cin >> option;
        cout << endl;

        if (option == 'b') { 
            prefixesToSuffixes = buildMap(words, nGrams, filename);
            cout << endl;
        }else if (option == 'p' && prefixesToSuffixes.size() > 0) {
            printMap(prefixesToSuffixes);
            cout << endl;
        }else if (option == 'g') {
            generateText(prefixesToSuffixes, maxWords);
            cout << endl;
        }
    } while (option != 'x' && option != 's');

    return option;
}

// checks whether the user inputs a file that exists and ensures a correct one is inputted
void checkFile (ifstream& inFile, string& filename) {
    inFile.open(filename);
    while (inFile.fail()) {
        cout << "Invalid file, try again:  ";
        cin >> filename;
        inFile.open(filename);
    }
}

// reads each word in the file and inserts each word into the vector words 
void readFile(ifstream& inFile, vector<string>& words) {
    string word;

    while (inFile >> word) {
        words.push_back(word);
    }
    inFile.close();  
}

// creates a map that will store prefixes to suffixes by iterating through words size
// returns a map filled with all prefixes (keys) found and its suffixe(s) (value)
map<vector<string>, vector<string>> buildMap(vector<string>& words, unsigned int nGrams, string filename) {
    cout << "...Building map: " << filename << "..." << endl;

    map<vector<string>, vector<string>> prefixesToSuffixes; // will be used to store prefixes to its corresponding suffixes
    // iterates through the all the elements in words
    for (unsigned int i = 0; i < words.size(); ++i) {
        findPrefixesToSuffixes(prefixesToSuffixes, words, nGrams, i); // updates prefixesToSuffixes map by storing prefixes -> suffix
    }

    return prefixesToSuffixes;
}

// updates prefixesToSuffixes by storing beginning word (i + j) then iterating with j till nGrams - 1 
// to store all nGrams in prefixes before reaching its suffix and once j reaches nGrams - 1 the suffix is saved
// at the end of the for loop the prefixes -> suffix is stored in prefixesToSuffixes
// will store duplicate suffixes if the current prefixes are found again in prefixesToSuffixes
void findPrefixesToSuffixes(map<vector<string>, vector<string>>& prefixesToSuffixes, vector<string>& words, unsigned int nGrams, unsigned int i) {
    vector<string> prefixes;
    string suffix;

    for (unsigned int j = 0; j < nGrams; ++j) { 
        if (j == nGrams - 1 && i + j >= words.size()) { // checks to store suffix when wrapping is necessary
            suffix = words[(i + j) - words.size()];
        }else if (j == nGrams - 1) { // checks to store a suffix when no wrapping is necessary
            suffix = words[i + j];
        }else if (i + j >= words.size()) { // checks for out-of-bounds prefixes
            prefixes.push_back(words[(i + j) - words.size()]); // allows for wrapping when storing a prefix
        }else {
            prefixes.push_back(words[i + j]); // stores a prefix when no wrapping is necessary
        }
    }
    prefixesToSuffixes[prefixes].push_back(suffix); // adds a new suffix (value) corresponding to its prefix (key)
}

// iterates through the map prefixesToSuffixes
// and prints out the built map from prefix to suffixes
void printMap(map<vector<string>, vector<string>>& prefixesToSuffixes) {
    for (auto [prefixes, suffixes] : prefixesToSuffixes) {
        cout << "{";
        printPrefixes(prefixes); // prints the current prefixes (key)
        cout << "} -> {";
        printSuffixes(suffixes); // prints the current suffixe(s) (value)
        cout << "}" << endl;
    }
}

// prints out the given prefixes
void printPrefixes(const vector<string>& prefixes) {
    for (unsigned int i = 0; i < prefixes.size(); ++i) {
        if (i == prefixes.size() - 1) { // checks for last word to avoid adding unnecessary spacing between words for prefixes
            cout << prefixes[i];
        }else {
            cout << prefixes[i] << " ";
        }
    }
}

// prints out the given suffixes 
void printSuffixes(const vector<string>& suffixes) {
    for (unsigned int i = 0; i < suffixes.size(); ++i) {
        if (i == suffixes.size() - 1) { // checks for last word to avoid adding unnecessary spacing between words for suffixes
            cout << suffixes[i];
        }else {
            cout << suffixes[i] << " ";
        }
    }
}

// finds a random location to start (startLocation) and stores its prefixes found in the map prefixesToSuffixes 
// in wordsGenerated and will store in window (queue) with all the prefixes found
// the window is updated by removing an old prefix and adding a new suffix 
// then using the updated window (the new set of prefixes) we find the next suffix
// each suffix is continously stored in wordsGenerated until the maxWords are met
void generateText(map<vector<string>, vector<string>>& prefixesToSuffixes, int maxWords) {
    queue<string> window; // will keep track of prefixes to search for in the map
    vector<string> wordsGenerated; // will store random generated words
    unsigned int currKeyIndex = 0;
    int maxKeyIndex = prefixesToSuffixes.size() - 1; 
    unsigned int startLocation = randomInteger(0, maxKeyIndex); // use to find the random starting prefixes

    // iterates through the prefixesToSuffixes (map) until startLocation is found on the map
    for (auto [prefixes, suffixes] : prefixesToSuffixes) {
        if (currKeyIndex == startLocation) {
            storeStartingPointPrefixes(prefixes, wordsGenerated, window, currKeyIndex, startLocation); // calls storeStartingPointPrefixes() to store the prefixes found in startLocationi
            break;
        }
        currKeyIndex++;
    }

    int wordsGeneratedSize = wordsGenerated.size();

    // continues to iterate until wordsGeneratedSize meets the number of maxWords 
    while (wordsGeneratedSize != maxWords) { 
        queue<string> tempWindow = window;
        vector<string> currPrefixes;

        // stores all prefixes found in tempWindow in currPrefixes
        while (!tempWindow.empty()) {
            currPrefixes.push_back(tempWindow.front());
            tempWindow.pop();
        }

        vector<string> tempSuffixes = prefixesToSuffixes[currPrefixes]; // finds currPrefixes in the map (key) and assigns its value(s) to tempSuffixes
        unsigned int randomSuffixInd = randomInteger(0, tempSuffixes.size() - 1);

        window.push(tempSuffixes[randomSuffixInd]); // stores a random suffix found in tempSuffixes 
        window.pop(); 
        wordsGenerated.push_back(tempSuffixes[randomSuffixInd]); // adds a new words to wordsGenerated (the random suffix)
        wordsGeneratedSize = wordsGenerated.size(); 
    }

    printGeneratedText(wordsGenerated); // calls printGeneratedText() to print the newly generated words
}

// interates through the prefixes and stores each prefix in wordsGenerated (vector) and window (queue)
// will be the first words in wordsGenerated
void storeStartingPointPrefixes(vector<string> prefixes, vector<string>& wordsGenerated, queue<string>& window, unsigned int currKeyIndex, unsigned int startLocation) {
    for (unsigned i = 0; i < prefixes.size(); ++i) { // iterates through current key's vector
        wordsGenerated.push_back(prefixes[i]);
        window.push(prefixes[i]);
    }
}

// prints generatedWords
void printGeneratedText(vector<string> wordsGenerated) {

    cout << "...";
    for (unsigned int i = 0; i < wordsGenerated.size(); ++i) {
        if (i == wordsGenerated.size() - 1) {
            cout << wordsGenerated[i];
        }else {
            cout << wordsGenerated[i] << " ";
        }
    }
    cout << "..." << endl;
}