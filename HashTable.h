// HashTable.h - hash table with CHAINING that stores users by username
// Login becomes O(1) on average because we jump straight to the right bucket
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "User.h"

const int TABLE_SIZE = 31;              // number of buckets (a prime number spreads keys well)

class HashNode {                        // one entry inside a bucket's chain
public:
    User* user;                         // pointer to the stored user
    HashNode* next;                     // next entry in the same bucket (collision chain)
    HashNode(User* u) {                 // constructor
        user = u;
        next = nullptr;
    }
};

class HashTable {
private:
    HashNode* buckets[TABLE_SIZE];      // array of linked lists
    int count;                          // total users stored

    int hashFunction(const string& key) const {    // turns a username into a bucket number
        int h = 0;                      // running hash value
        string lower = toLower(key);    // usernames are not case sensitive
        for (size_t i = 0; i < lower.length(); i++) {
            h = (h * 31 + (unsigned char)lower[i]) % TABLE_SIZE;   // mix each character in
        }
        return h;                       // always between 0 and TABLE_SIZE - 1
    }

public:
    HashTable() {                       // constructor
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = nullptr;       // every bucket starts empty
        }
        count = 0;
    }

    ~HashTable() {                      // destructor: frees every node and every user
        for (int i = 0; i < TABLE_SIZE; i++) {     // check each bucket
            HashNode* current = buckets[i];
            while (current != nullptr) {           // walk the chain
                HashNode* temp = current;          // remember this node
                current = current->next;           // move on
                delete temp->user;                 // delete the user object
                delete temp;                       // delete the node
            }
        }
    }

    User* find(const string& username) const {     // search: O(1) average
        int index = hashFunction(username);        // which bucket?
        HashNode* current = buckets[index];        // first node of that bucket
        while (current != nullptr) {               // walk the chain
            if (toLower(current->user->username) == toLower(username)) {
                return current->user;              // found the user
            }
            current = current->next;
        }
        return nullptr;                            // not found
    }

    bool insert(User* u) {                         // add a user: O(1) average
        if (find(u->username) != nullptr) return false;   // username already taken
        int index = hashFunction(u->username);     // choose bucket
        HashNode* node = new HashNode(u);          // create node
        node->next = buckets[index];               // new node points to the old first node
        buckets[index] = node;                     // new node becomes the first node
        count++;
        return true;
    }

    bool remove(const string& username) {          // delete a user (also frees the User object)
        int index = hashFunction(username);
        HashNode* previous = nullptr;
        HashNode* current = buckets[index];
        while (current != nullptr) {
            if (toLower(current->user->username) == toLower(username)) {
                if (previous == nullptr) {         // first node in the chain
                    buckets[index] = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current->user;              // free the user
                delete current;                    // free the node
                count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;                              // user did not exist
    }

    int collect(User* out[], int maxCount) const { // copy all user pointers into an array
        int total = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {     // every bucket
            HashNode* current = buckets[i];
            while (current != nullptr && total < maxCount) {
                out[total] = current->user;
                total++;
                current = current->next;
            }
        }
        return total;
    }

    int getCount() const {                         // number of users
        return count;
    }
};

#endif
