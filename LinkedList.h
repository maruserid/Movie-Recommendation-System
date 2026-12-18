// LinkedList.h - singly linked list of movie ids (used for each user's WATCHLIST)
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

class ListNode {                        // one box of the chain
public:
    int movieId;                        // the data stored in this box
    ListNode* next;                     // arrow pointing to the next box (nullptr = end)
    ListNode(int id) {                  // constructor
        movieId = id;                   // store the id
        next = nullptr;                 // new box points to nothing yet
    }
};

class LinkedList {
private:
    ListNode* head;                     // first box of the chain
    int size;                           // how many boxes exist

public:
    LinkedList() {                      // constructor: start with an empty list
        head = nullptr;                 // no boxes yet
        size = 0;                       // size is zero
    }

    ~LinkedList() {                     // destructor: runs automatically when the list dies
        clear();                        // free all memory
    }

    void clear() {                      // deletes every box
        while (head != nullptr) {       // repeat until the list is empty
            ListNode* temp = head;      // remember the first box
            head = head->next;          // move head to the second box
            delete temp;                // free the old first box
        }
        size = 0;                       // list is empty now
    }

    bool contains(int id) const {       // searches the list: O(n)
        ListNode* current = head;       // start at the first box
        while (current != nullptr) {    // walk until the end
            if (current->movieId == id) return true;   // found it
            current = current->next;    // go to the next box
        }
        return false;                   // reached the end without finding it
    }

    bool addEnd(int id) {               // adds at the end; returns false for duplicates
        if (contains(id)) return false; // no duplicate movies in a watchlist
        ListNode* box = new ListNode(id);   // create the new box
        if (head == nullptr) {          // list was empty
            head = box;                 // new box becomes the first box
        } else {                        // list has boxes
            ListNode* current = head;   // start at the first box
            while (current->next != nullptr) {   // walk to the last box
                current = current->next;
            }
            current->next = box;        // attach the new box after the last one
        }
        size++;                         // one more box
        return true;                    // added successfully
    }

    bool removeId(int id) {             // deletes the box that holds 'id'
        ListNode* previous = nullptr;   // box before the current one
        ListNode* current = head;       // box we are checking
        while (current != nullptr) {    // walk through the list
            if (current->movieId == id) {          // found the box to delete
                if (previous == nullptr) {         // it is the first box
                    head = current->next;          // head jumps to the second box
                } else {                           // it is in the middle or end
                    previous->next = current->next;   // skip over the deleted box
                }
                delete current;                    // free its memory
                size--;                            // one less box
                return true;                       // deleted
            }
            previous = current;         // move both pointers one step forward
            current = current->next;
        }
        return false;                   // id was not in the list
    }

    int getSize() const {               // returns number of items
        return size;
    }

    int toArray(int out[], int maxCount) const {   // copies ids into an array, returns how many
        int count = 0;                  // items copied so far
        ListNode* current = head;       // start from the first box
        while (current != nullptr && count < maxCount) {   // walk while there is space
            out[count] = current->movieId;   // copy the id
            count++;                    // one more copied
            current = current->next;    // next box
        }
        return count;                   // number of ids copied
    }
};

#endif
