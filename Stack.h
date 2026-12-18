// Stack.h - stack built with an ARRAY (LIFO: last in, first out)
// Used for the "RECENTLY VIEWED" movies (the movie you opened last is on top)
#ifndef STACK_H
#define STACK_H

const int STACK_CAPACITY = 5;           // we only remember the last 5 viewed movies

class Stack {
private:
    int items[STACK_CAPACITY];          // the array that holds the data
    int top;                            // index of the top item (-1 means empty)

public:
    Stack() {                           // constructor
        top = -1;                       // empty stack
    }

    bool isEmpty() const {              // true if nothing is stored
        return top == -1;
    }

    bool isFull() const {               // true if the array is full
        return top == STACK_CAPACITY - 1;
    }

    void removeId(int id) {             // delete a specific id from inside the stack
        for (int i = 0; i <= top; i++) {           // look at every item
            if (items[i] == id) {                  // found it
                for (int j = i; j < top; j++) {    // shift everything after it one step left
                    items[j] = items[j + 1];
                }
                top--;                             // stack is now one item smaller
                return;                            // done
            }
        }
    }

    void push(int id) {                 // put a movie on top of the stack
        removeId(id);                   // if it is already inside, remove the old copy first
        if (isFull()) {                 // no space left
            for (int i = 0; i < top; i++) {        // drop the bottom (oldest) item by shifting left
                items[i] = items[i + 1];
            }
            top--;                      // make room at the top
        }
        top++;                          // move top up by one
        items[top] = id;                // store the new id on top
    }

    int pop() {                         // remove and return the top item
        if (isEmpty()) return -1;       // nothing to pop
        int id = items[top];            // read top item
        top--;                          // move top down
        return id;                      // return it
    }

    int toArray(int out[]) const {      // copy items to an array, newest first
        int count = 0;
        for (int i = top; i >= 0; i--) {           // walk from the top to the bottom
            out[count] = items[i];
            count++;
        }
        return count;
    }
};

#endif
