// Queue.h - queue built with a LINKED LIST (FIFO: first in, first out)
// Used for the user's RECOMMENDATION HISTORY (oldest entry leaves when the queue is full)
#ifndef QUEUE_H
#define QUEUE_H

class QueueNode {                       // one box of the queue
public:
    int movieId;                        // stored movie id
    QueueNode* next;                    // pointer to the box behind this one
    QueueNode(int id) {                 // constructor
        movieId = id;                   // store id
        next = nullptr;                 // nobody behind it yet
    }
};

class Queue {
private:
    QueueNode* front;                   // first person in the line (leaves first)
    QueueNode* rear;                    // last person in the line (newest)
    int size;                           // current number of items
    int capacity;                       // maximum items allowed

public:
    Queue(int cap = 10) {               // constructor with default capacity 10
        front = nullptr;                // empty queue
        rear = nullptr;
        size = 0;
        capacity = cap;
    }

    ~Queue() {                          // destructor frees memory
        while (front != nullptr) {      // until the queue is empty
            dequeue();                  // remove from the front
        }
    }

    bool contains(int id) const {       // linear search
        QueueNode* current = front;     // start at the front
        while (current != nullptr) {    // walk to the end
            if (current->movieId == id) return true;   // found
            current = current->next;
        }
        return false;                   // not found
    }

    void enqueue(int id) {              // add a new item at the rear: O(1)
        if (contains(id)) return;       // do not store the same movie twice
        if (size == capacity) {         // queue is full
            dequeue();                  // throw away the oldest item
        }
        QueueNode* box = new QueueNode(id);   // create new box
        if (rear == nullptr) {          // queue was empty
            front = box;                // first and last are the same box
            rear = box;
        } else {                        // queue had items
            rear->next = box;           // old last box points to the new one
            rear = box;                 // new box is now the last
        }
        size++;                         // one more item
    }

    int dequeue() {                     // remove the front item: O(1)
        if (front == nullptr) return -1;   // nothing to remove
        QueueNode* temp = front;        // remember the front box
        int id = temp->movieId;         // save its data
        front = front->next;            // second box becomes the front
        if (front == nullptr) {         // queue became empty
            rear = nullptr;             // rear must be cleared too
        }
        delete temp;                    // free memory
        size--;                         // one less item
        return id;                      // return the removed id
    }

    void removeId(int id) {             // remove a specific id (used when admin deletes a movie)
        QueueNode* previous = nullptr;  // box before current
        QueueNode* current = front;     // box being checked
        while (current != nullptr) {    // walk through the queue
            if (current->movieId == id) {          // found it
                if (previous == nullptr) {         // it is the front
                    front = current->next;
                } else {                           // somewhere behind the front
                    previous->next = current->next;
                }
                if (current == rear) {             // we deleted the last box
                    rear = previous;               // rear moves one step back
                }
                delete current;                    // free memory
                size--;
                return;                            // ids are unique, so we can stop
            }
            previous = current;         // move forward
            current = current->next;
        }
    }

    int toArray(int out[], int maxCount) const {   // copy items (oldest first) into an array
        int count = 0;
        QueueNode* current = front;
        while (current != nullptr && count < maxCount) {
            out[count] = current->movieId;
            count++;
            current = current->next;
        }
        return count;
    }
};

#endif
