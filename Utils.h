// Utils.h - small helper functions used everywhere in the project
#ifndef UTILS_H                 // header guard: stops this file from being included twice
#define UTILS_H                 // define the guard name

#include <iostream>             // cin and cout for input/output
#include <string>               // the string class
#include <cstdlib>              // exit() and atof()

using namespace std;            // lets us write string instead of std::string

// turns every capital letter into a small letter so "Action" and "action" match
inline string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++) {          // visit every character of the string
        if (s[i] >= 'A' && s[i] <= 'Z') {              // is this character a capital letter?
            s[i] = s[i] + 32;                          // ASCII trick: adding 32 makes it small
        }
    }
    return s;                                          // return the lowercase copy
}

// checks if 'part' appears anywhere inside 'text' (ignores upper/lower case)
inline bool containsText(const string& text, const string& part) {
    return toLower(text).find(toLower(part)) != string::npos;   // npos means "not found"
}

// converts text such as "42" or "-1" into an int (we avoid stoi so bad text never crashes us)
inline int toInt(const string& s) {
    int result = 0;                                    // number we are building
    bool negative = false;                             // remembers if there was a minus sign
    for (size_t i = 0; i < s.length(); i++) {          // look at each character
        if (i == 0 && s[i] == '-') {                   // minus sign only counts at the start
            negative = true;                           // remember it
        } else if (s[i] >= '0' && s[i] <= '9') {       // is it a digit?
            result = result * 10 + (s[i] - '0');       // shift old digits left and add the new one
        }
    }
    return negative ? -result : result;                // apply the sign and return
}

// converts text such as "4.3" into a double
inline double toDouble(const string& s) {
    return atof(s.c_str());                            // atof reads a decimal number from C-style text
}

// breaks a line into pieces wherever 'delimiter' appears, e.g. "a|b|c" -> a, b, c
inline int splitLine(const string& line, char delimiter, string parts[], int maxParts) {
    int count = 0;                                     // how many pieces we have found
    string current = "";                               // the piece we are building right now
    for (size_t i = 0; i < line.length(); i++) {       // go through the whole line
        if (line[i] == delimiter) {                    // reached a separator
            if (count < maxParts) {                    // make sure the array has space
                parts[count] = current;                // save the finished piece
                count++;                               // one more piece found
            }
            current = "";                              // start a fresh piece
        } else if (line[i] != '\r') {                  // ignore Windows line-ending characters
            current += line[i];                        // add this character to the current piece
        }
    }
    if (count < maxParts) {                            // the last piece has no separator after it
        parts[count] = current;                        // save it
        count++;                                       // count it
    }
    return count;                                      // tell the caller how many pieces we found
}

// reads one full line from the keyboard after showing a message
inline string readLine(const string& prompt) {
    cout << prompt;                                    // show the question
    string text;                                       // place to store the answer
    if (!getline(cin, text)) {                         // getline fails if the input has ended
        cout << "\nInput ended. Goodbye!\n";           // say goodbye politely
        exit(0);                                       // stop the program (data is already saved)
    }
    return text;                                       // give the answer back
}

// keeps asking until the user types a whole number between low and high
inline int readInt(const string& prompt, int low, int high) {
    while (true) {                                     // repeat until we get a valid answer
        string text = readLine(prompt);                // read what the user typed
        bool valid = !text.empty() && text.length() <= 6;   // must not be empty or too long
        for (size_t i = 0; i < text.length(); i++) {   // check every character
            if (text[i] < '0' || text[i] > '9') {      // anything that is not a digit is invalid
                valid = false;                         // mark the input as bad
            }
        }
        if (valid) {                                   // only convert if it looks like a number
            int value = toInt(text);                   // convert text to number
            if (value >= low && value <= high) {       // check it is inside the allowed range
                return value;                          // success
            }
        }
        cout << "  Invalid input. Please enter a number from " << low << " to " << high << ".\n";
    }
}

// asks a yes/no question and returns true for yes
inline bool readYesNo(const string& prompt) {
    while (true) {                                     // repeat until answer is y or n
        string text = toLower(readLine(prompt + " (y/n): "));   // read and lowercase the answer
        if (text == "y" || text == "yes") return true; // user said yes
        if (text == "n" || text == "no") return false; // user said no
        cout << "  Please type y or n.\n";             // ask again
    }
}

// the '|' character separates fields in our text files, so users must not type it
inline bool hasBadChar(const string& s) {
    return s.find('|') != string::npos;                // true if '|' exists in the text
}

// asks for text until it is not empty and has no '|' character
inline string readClean(const string& prompt) {
    while (true) {                                     // repeat until valid
        string text = readLine(prompt);                // read the answer
        if (!text.empty() && !hasBadChar(text)) {      // not empty and no forbidden character
            return text;                               // valid, return it
        }
        cout << "  This field cannot be empty or contain the '|' character.\n";
    }
}

#endif                                                 // end of header guard
