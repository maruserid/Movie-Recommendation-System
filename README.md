# CineMatch - Movie Recommendation System (C++ CLI)

A Letterboxd-style console application built for the CS-214 Data Structures & Algorithms semester project at GIKI.

## Features
- Register / login / forgot password, admin panel
- Personalized recommendations (genre + language + rating + popularity + similar-movie graph)
- Search by title, genre, year, director
- Like / dislike, 1-5 star ratings, watchlist, recently viewed, recommendation history
- Trending, top rated, browse A-Z
- Everything saved in text files (movies.txt, users.txt, activity.txt, lists.txt)

## Data structures used
| Feature | Data structure / algorithm |
|---|---|
| Movie storage | Array + binary search (by id) |
| User accounts / login | Hash table with chaining |
| Watchlist | Singly linked list |
| Recommendation history | Queue (linked list) |
| Recently viewed | Stack (array) |
| Browse A-Z, exact title search | Binary search tree (recursion) |
| Similar movies | Graph (adjacency matrix) + BFS |
| Recommendations, trending, top rated | Merge sort (recursion) |
| Search results by year | Insertion sort |
| Persistence | File handling (ifstream / ofstream) |

## Build and run
```
g++ -std=c++11 main.cpp -o cinematch
./cinematch
```
Default admin account: `admin` / `admin123`
=======
# Movie-Recommendation-System
A C++ Movie Recommendation System using Data Structures and Algorithms.

