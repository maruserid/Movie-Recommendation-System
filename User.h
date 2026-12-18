// User.h - the User class (normal users and the admin are both Users)
#ifndef USER_H
#define USER_H

#include "Movie.h"              // for MAX_ID and the string class
#include "LinkedList.h"         // watchlist
#include "Queue.h"              // recommendation history
#include "Stack.h"              // recently viewed

class User {
public:
    string username;            // login name (unique)
    string password;            // password (kept as plain text to keep the project simple)
    string name;                // full name
    string email;               // email (unique)
    bool isAdmin;               // true for the administrator account

    string favGenres[3];        // up to 3 favourite genres (ARRAY)
    int genreCount;             // how many of them are filled
    string language;            // preferred language ("Any" if no preference)

    int liked[MAX_ID];          // liked[movieId]: 1 = like, -1 = dislike, 0 = no opinion
    int myRating[MAX_ID];       // myRating[movieId]: 1..5 stars, 0 = not rated

    LinkedList watchlist;       // movies the user wants to watch (LINKED LIST)
    Queue history;              // recommendation history (QUEUE using linked list)
    Stack recentlyViewed;       // recently opened movies (STACK using array)

    User() : history(10) {      // history queue can hold 10 movies
        isAdmin = false;        // normal user by default
        genreCount = 0;         // no genres chosen yet
        language = "Any";       // no language preference yet
        for (int i = 0; i < MAX_ID; i++) {   // clear both arrays
            liked[i] = 0;       // no like/dislike
            myRating[i] = 0;    // no rating
        }
    }
};

#endif
