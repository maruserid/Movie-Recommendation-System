// Movie.h - the Movie class (one object = one movie)
#ifndef MOVIE_H
#define MOVIE_H

#include <iomanip>              // setw and setprecision for neat output
#include "Utils.h"              // our helper functions

const int MAX_ID = 200;         // movie IDs go from 1 to 199 (used as array indexes everywhere)

class Movie {
public:
    int id;                     // unique number of the movie
    string title;               // movie name
    int year;                   // release year
    string genre;               // main genre (Action, Comedy ...)
    string language;            // spoken language
    string director;            // director name
    double rating;              // average rating out of 5 (like Letterboxd)
    int votes;                  // how many people have rated it
    int popularity;             // popularity score from 0 to 100+ (used for Trending)
    string description;         // short story summary

    Movie() {                   // default constructor: gives every number a safe starting value
        id = 0;                 // no id yet
        year = 0;               // no year yet
        rating = 0;             // no rating yet
        votes = 0;              // nobody voted yet
        popularity = 0;         // not popular yet
    }

    // updates the average when a user rates the movie (oldStars = 0 means first time rating)
    void applyRating(int newStars, int oldStars) {
        double total = rating * votes;          // rebuild the total of all stars given so far
        if (oldStars > 0) {                     // the user is changing an old rating
            total = total - oldStars;           // remove the old stars from the total
        } else {                                // this is a brand-new vote
            votes++;                            // one more person has voted
        }
        total = total + newStars;               // add the new stars
        rating = total / votes;                 // new average
    }

    // prints one neat line (used in lists)
    void printRow() const {
        cout << "  [" << setw(3) << id << "] "                       // movie id in a fixed width
             << left << setw(30) << title << right                   // title padded to 30 characters
             << " " << year << "  "                                  // release year
             << left << setw(10) << genre << right                   // genre padded to 10 characters
             << fixed << setprecision(1) << rating << "/5" << endl;  // rating with 1 decimal
    }

    // prints the full details screen
    void printDetails() const {
        cout << "\n=====================================================\n";
        cout << "  " << title << " (" << year << ")\n";              // title and year
        cout << "=====================================================\n";
        cout << "  Genre      : " << genre << endl;                  // genre
        cout << "  Language   : " << language << endl;               // language
        cout << "  Director   : " << director << endl;               // director
        cout << "  Rating     : " << fixed << setprecision(1) << rating
             << "/5  (" << votes << " ratings)" << endl;             // average and vote count
        cout << "  Popularity : " << popularity << endl;             // popularity score
        cout << "  Story      : " << description << endl;            // description
        cout << "=====================================================\n";
    }
};

#endif
