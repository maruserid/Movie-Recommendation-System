// main.cpp - CineMatch

#include <iostream>             // cout / cin
#include <fstream>              // file handling (ifstream = read, ofstream = write)
#include <iomanip>              // setw / setprecision
#include <string>               // string class
#include "Utils.h"              // helper functions
#include "Movie.h"              // Movie class
#include "User.h"               // User class
#include "HashTable.h"          // users stored in a hash table
#include "BST.h"                // titles stored in a binary search tree
#include "Graph.h"              // similar-movies graph
#include "Sorting.h"            // merge sort + insertion sort

const int MAX_USERS = 500;      // maximum number of accounts
const int MAX_LIST = 30;        // maximum number of different genres / languages

class MovieApp {
private:
    Movie movies[MAX_ID];       // ARRAY of all movies, always kept sorted by id
    int movieCount;             // how many movies are stored
    HashTable users;            // all accounts (HASH TABLE)
    BST titleTree;              // movies sorted by title (TREE)
    Graph graph;                // which movies are similar (GRAPH)
    User* currentUser;          // the person who is logged in right now (nullptr if nobody)

    // SEARCHING HELPERS

    // BINARY SEARCH on the movies array - O(log n)
    int findMovieIndex(int id) const {
        int low = 0;                            // left end of the search area
        int high = movieCount - 1;              // right end of the search area
        while (low <= high) {                   // repeat while the area is not empty
            int mid = (low + high) / 2;         // look at the middle element
            if (movies[mid].id == id) {         // found it
                return mid;
            } else if (movies[mid].id < id) {   // id is bigger: search the right half
                low = mid + 1;
            } else {                            // id is smaller: search the left half
                high = mid - 1;
            }
        }
        return -1;                              // not found
    }

    // collects the different genres (useGenre = true) or languages (false) into out[]
    int collectDistinct(bool useGenre, string out[]) const {
        int count = 0;                          // how many different values so far
        for (int i = 0; i < movieCount; i++) {  // check every movie
            string value = useGenre ? movies[i].genre : movies[i].language;   // pick the field
            bool exists = false;                // have we already stored this value?
            for (int j = 0; j < count; j++) {   // linear search in out[]
                if (toLower(out[j]) == toLower(value)) exists = true;
            }
            if (!exists && count < MAX_LIST) {  // new value and there is space
                out[count] = value;
                count++;
            }
        }
        return count;
    }

    // joins ids into text like "3,7,9" (used when saving to a file)
    string joinIds(const int ids[], int n) const {
        string text = "";
        for (int i = 0; i < n; i++) {
            if (i > 0) text += ",";             // comma between numbers
            text += to_string(ids[i]);          // number -> text
        }
        return text;
    }

    // builds the tree and the graph again (call this whenever movies are added/changed/deleted)
    void rebuildStructures() {
        titleTree.clear();                      // empty the tree
        graph.clear();                          // remove all edges
        for (int i = 0; i < movieCount; i++) {  // put every movie in the tree
            titleTree.insert(movies[i].title, movies[i].id);
        }
        for (int i = 0; i < movieCount; i++) {          // compare every pair of movies
            for (int j = i + 1; j < movieCount; j++) {
                bool sameGenre = toLower(movies[i].genre) == toLower(movies[j].genre);
                bool sameDirector = toLower(movies[i].director) == toLower(movies[j].director);
                if (sameGenre || sameDirector) {        // similar movies get an edge
                    graph.addEdge(movies[i].id, movies[j].id);
                }
            }
        }
    }

    // FILE HANDLING

    void loadMovies() {
        ifstream file("movies.txt");            // open the movie file for reading
        if (!file) {                            // file missing?
            cout << "Warning: movies.txt not found. Starting with no movies.\n";
            return;
        }
        string line;                            // one line of the file
        while (getline(file, line) && movieCount < MAX_ID - 1) {   // read line by line
            string p[10];                       // the 10 fields of one line
            int n = splitLine(line, '|', p, 10);   // split by '|'
            if (n < 10) continue;               // broken line: skip it
            Movie m;                            // build a movie object
            m.id = toInt(p[0]);
            m.title = p[1];
            m.year = toInt(p[2]);
            m.genre = p[3];
            m.language = p[4];
            m.director = p[5];
            m.rating = toDouble(p[6]);
            m.votes = toInt(p[7]);
            m.popularity = toInt(p[8]);
            m.description = p[9];
            if (m.id < 1 || m.id >= MAX_ID) continue;                          // id out of range
            if (movieCount > 0 && m.id <= movies[movieCount - 1].id) continue; // ids must increase
            movies[movieCount] = m;             // store in the array
            movieCount++;
        }
    }

    void saveMovies() {
        ofstream file("movies.txt");            // open (and overwrite) the movie file
        for (int i = 0; i < movieCount; i++) {  // write every movie on its own line
            file << movies[i].id << "|" << movies[i].title << "|" << movies[i].year << "|"
                 << movies[i].genre << "|" << movies[i].language << "|" << movies[i].director << "|"
                 << movies[i].rating << "|" << movies[i].votes << "|" << movies[i].popularity << "|"
                 << movies[i].description << "\n";
        }
    }

    void loadUsers() {
        string line;                            // current line

        ifstream usersFile("users.txt");        // accounts 
        while (getline(usersFile, line)) {
            string p[7];
            int n = splitLine(line, '|', p, 7);
            if (n < 7) continue;                // broken line
            User* u = new User();               // create the user object on the heap
            u->username = p[0];
            u->password = p[1];
            u->name = p[2];
            u->email = p[3];
            u->isAdmin = (p[4] == "1");
            string g[3];                        // favourite genres are stored as "Action,Comedy"
            int gn = splitLine(p[5], ',', g, 3);
            for (int i = 0; i < gn; i++) {
                if (g[i] != "" && u->genreCount < 3) {
                    u->favGenres[u->genreCount] = g[i];
                    u->genreCount++;
                }
            }
            u->language = p[6];
            if (!users.insert(u)) delete u;     // duplicate username: throw the object away
        }

        ifstream activityFile("activity.txt");  // likes and ratings
        while (getline(activityFile, line)) {
            string p[4];
            if (splitLine(line, '|', p, 4) < 4) continue;
            User* u = users.find(p[0]);         // hash table lookup
            int id = toInt(p[1]);
            if (u != nullptr && id > 0 && id < MAX_ID) {
                u->liked[id] = toInt(p[2]);
                u->myRating[id] = toInt(p[3]);
            }
        }

        ifstream listsFile("lists.txt");        // watchlist and history
        while (getline(listsFile, line)) {
            string p[3];
            if (splitLine(line, '|', p, 3) < 3) continue;
            User* u = users.find(p[0]);
            if (u == nullptr) continue;
            string ids[MAX_ID];                 // ids are stored as "3,7,9"
            int wn = splitLine(p[1], ',', ids, MAX_ID);     // watchlist
            for (int i = 0; i < wn; i++) {
                int id = toInt(ids[i]);
                if (ids[i] != "" && findMovieIndex(id) != -1) u->watchlist.addEnd(id);
            }
            int hn = splitLine(p[2], ',', ids, MAX_ID);     // history
            for (int i = 0; i < hn; i++) {
                int id = toInt(ids[i]);
                if (ids[i] != "" && findMovieIndex(id) != -1) u->history.enqueue(id);
            }
        }
    }

    void saveUsers() {
        ofstream usersFile("users.txt");        // three output files
        ofstream activityFile("activity.txt");
        ofstream listsFile("lists.txt");
        User* all[MAX_USERS];                   // array that will hold every user pointer
        int total = users.collect(all, MAX_USERS);
        for (int i = 0; i < total; i++) {
            User* u = all[i];
            string genres = "";                 // "Action,Comedy"
            for (int g = 0; g < u->genreCount; g++) {
                if (g > 0) genres += ",";
                genres += u->favGenres[g];
            }
            usersFile << u->username << "|" << u->password << "|" << u->name << "|" << u->email
                      << "|" << (u->isAdmin ? 1 : 0) << "|" << genres << "|" << u->language << "\n";
            for (int id = 1; id < MAX_ID; id++) {   // only write movies the user reacted to
                if (u->liked[id] != 0 || u->myRating[id] != 0) {
                    activityFile << u->username << "|" << id << "|" << u->liked[id]
                                 << "|" << u->myRating[id] << "\n";
                }
            }
            int w[MAX_ID];
            int wn = u->watchlist.toArray(w, MAX_ID);   // linked list -> array
            int h[MAX_ID];
            int hn = u->history.toArray(h, MAX_ID);     // queue -> array
            listsFile << u->username << "|" << joinIds(w, wn) << "|" << joinIds(h, hn) << "\n";
        }
    }

    void saveAll() {                            // save everything (called after every change)
        saveMovies();
        saveUsers();
    }

    void ensureAdminExists() {                  // first run: create the default admin account
        if (users.find("admin") == nullptr) {
            User* admin = new User();
            admin->username = "admin";
            admin->password = "admin123";
            admin->name = "System Administrator";
            admin->email = "admin@cinematch.com";
            admin->isAdmin = true;
            users.insert(admin);
            saveUsers();
        }
    }

    //  DISPLAY HELPERS

    string statusText(int id) const {           // "liked, rated 4/5, in watchlist"
        string text = "";
        if (currentUser->liked[id] == 1) text += "liked";
        if (currentUser->liked[id] == -1) text += "disliked";
        if (currentUser->myRating[id] > 0) {
            if (text != "") text += ", ";
            text += "rated " + to_string(currentUser->myRating[id]) + "/5";
        }
        if (currentUser->watchlist.contains(id)) {
            if (text != "") text += ", ";
            text += "in watchlist";
        }
        return text;
    }

    void showList(const int ids[], int n, bool showStatus) const {
        if (n == 0) {
            cout << "  (nothing to show)\n";
            return;
        }
        for (int i = 0; i < n; i++) {
            int idx = findMovieIndex(ids[i]);   // binary search
            if (idx == -1) continue;
            movies[idx].printRow();
            if (showStatus && currentUser != nullptr) {
                string s = statusText(ids[i]);
                if (s != "") cout << "          -> you: " << s << "\n";
            }
        }
    }

    // keeps asking for a movie id until the user types 0
    void openLoop(const int ids[], int n, bool showStatus) {
        if (n == 0) return;
        while (true) {
            int id = readInt("\nEnter a movie ID to open it (0 = go back): ", 0, MAX_ID - 1);
            if (id == 0) return;
            openMovie(id);
            cout << "\nBack to the list:\n";
            showList(ids, n, showStatus);
        }
    }

    void browseAndOpen(const int ids[], int n, bool showStatus) {
        showList(ids, n, showStatus);
        openLoop(ids, n, showStatus);
    }

    // takes the first 'limit' ids from a sorted ScoredMovie array
    int topIds(const ScoredMovie list[], int n, int limit, int ids[]) const {
        int count = (n < limit) ? n : limit;
        for (int i = 0; i < count; i++) ids[i] = list[i].id;
        return count;
    }

    //  RECOMMENDATION ENGINE 

    // gives every unseen movie a score, then sorts with merge sort (best first)
    int buildRecommendations(ScoredMovie result[]) const {
        int count = 0;
        for (int i = 0; i < movieCount; i++) {
            int id = movies[i].id;
            if (currentUser->liked[id] != 0 || currentUser->myRating[id] != 0) continue;  // already reacted
            double score = 0;
            for (int g = 0; g < currentUser->genreCount; g++) {      // favourite genre match
                if (toLower(movies[i].genre) == toLower(currentUser->favGenres[g])) {
                    score += 5 - g;                 // 1st favourite = +5, 2nd = +4, 3rd = +3
                }
            }
            if (toLower(movies[i].language) == toLower(currentUser->language)) {
                score += 2;                         // preferred language
            }
            score += movies[i].rating;              // better rated movies get more points
            score += movies[i].popularity / 50.0;   // popular movies get up to +2
            for (int other = 1; other < MAX_ID; other++) {     // look at GRAPH neighbours
                if (!graph.isConnected(id, other)) continue;   // not similar to this movie
                bool likedIt = (currentUser->liked[other] == 1) || (currentUser->myRating[other] >= 4);
                bool hatedIt = (currentUser->liked[other] == -1) ||
                               (currentUser->myRating[other] > 0 && currentUser->myRating[other] <= 2);
                if (likedIt) score += 1.5;          // similar to something the user loved
                if (hatedIt) score -= 1.0;          // similar to something the user disliked
            }
            result[count].id = id;
            result[count].score = score;
            count++;
        }
        mergeSort(result, 0, count - 1);            // sort: highest score first
        return count;
    }

    // MOVIE SCREEN 

    void openMovie(int id) {
        int idx = findMovieIndex(id);
        if (idx == -1) {
            cout << "  No movie with that ID.\n";
            return;
        }
        currentUser->recentlyViewed.push(id);       // STACK push
        while (true) {
            movies[idx].printDetails();
            string s = statusText(id);
            cout << "  Your status: " << (s == "" ? "nothing yet" : s) << "\n";
            cout << "\n  1. Like / un-like       2. Dislike / un-dislike\n";
            cout << "  3. Rate (1-5 stars)     4. Add to watchlist\n";
            cout << "  5. Remove from watchlist  6. Similar movies\n";
            cout << "  0. Back\n";
            int choice = readInt("Choose: ", 0, 6);
            if (choice == 0) return;
            if (choice == 1) {                      // like (toggle)
                if (currentUser->liked[id] == 1) {
                    currentUser->liked[id] = 0;
                    if (movies[idx].popularity > 0) movies[idx].popularity--;
                    cout << "  Like removed.\n";
                } else {
                    currentUser->liked[id] = 1;
                    movies[idx].popularity++;
                    cout << "  You liked this movie!\n";
                }
            } else if (choice == 2) {               // dislike (toggle)
                if (currentUser->liked[id] == -1) {
                    currentUser->liked[id] = 0;
                    cout << "  Dislike removed.\n";
                } else {
                    if (currentUser->liked[id] == 1 && movies[idx].popularity > 0) movies[idx].popularity--;
                    currentUser->liked[id] = -1;
                    cout << "  Noted. We will show you fewer movies like this.\n";
                }
            } else if (choice == 3) {               // star rating
                int stars = readInt("Your rating (1-5, 0 = cancel): ", 0, 5);
                if (stars > 0) {
                    movies[idx].applyRating(stars, currentUser->myRating[id]);
                    currentUser->myRating[id] = stars;
                    cout << "  Rating saved.\n";
                }
            } else if (choice == 4) {               // add to linked list
                if (currentUser->watchlist.addEnd(id)) cout << "  Added to your watchlist.\n";
                else cout << "  It is already in your watchlist.\n";
            } else if (choice == 5) {               // delete from linked list
                if (currentUser->watchlist.removeId(id)) cout << "  Removed from your watchlist.\n";
                else cout << "  It was not in your watchlist.\n";
            } else if (choice == 6) {
                showSimilar(id);
            }
            saveAll();                              // keep files up to date
        }
    }

    // uses BFS on the graph, then merge sort to rank the similar movies
    void showSimilar(int id) {
        int found[MAX_ID];
        int dist[MAX_ID];
        int n = graph.bfs(id, found, dist, MAX_ID, 2);     // up to 2 steps away
        ScoredMovie list[MAX_ID];
        for (int i = 0; i < n; i++) {
            int idx = findMovieIndex(found[i]);
            list[i].id = found[i];
            list[i].score = (3 - dist[i]) * 10 + movies[idx].rating;  // closer movies rank higher
        }
        mergeSort(list, 0, n - 1);
        int ids[10];
        int shown = topIds(list, n, 5, ids);
        cout << "\n  Movies similar to this one:\n";
        showList(ids, shown, false);
    }

    //  USER FEATURES 

    void showHome() {
        ScoredMovie recs[MAX_ID];
        int n = buildRecommendations(recs);
        cout << "\n----- RECOMMENDED FOR YOU -----\n";
        if (n == 0) {
            cout << "  You have reacted to every movie. Check Trending or ask the admin to add more!\n";
            return;
        }
        int ids[10];
        int shown = topIds(recs, n, 10, ids);
        for (int i = 0; i < shown; i++) {
            int idx = findMovieIndex(ids[i]);
            movies[idx].printRow();
            cout << "          match score: " << fixed << setprecision(1) << recs[i].score << "\n";
            currentUser->history.enqueue(ids[i]);        // QUEUE: remember we recommended it
        }
        saveAll();
        openLoop(ids, shown, true);
    }

    void showTrending() {
        ScoredMovie list[MAX_ID];
        for (int i = 0; i < movieCount; i++) {
            list[i].id = movies[i].id;
            list[i].score = movies[i].popularity;        // sort by popularity
        }
        mergeSort(list, 0, movieCount - 1);
        int ids[10];
        int shown = topIds(list, movieCount, 10, ids);
        cout << "\n----- TRENDING NOW -----\n";
        browseAndOpen(ids, shown, true);
    }

    void showTopRated() {
        ScoredMovie list[MAX_ID];
        for (int i = 0; i < movieCount; i++) {
            list[i].id = movies[i].id;
            list[i].score = movies[i].rating;            // sort by rating
        }
        mergeSort(list, 0, movieCount - 1);
        int ids[10];
        int shown = topIds(list, movieCount, 10, ids);
        cout << "\n----- TOP RATED -----\n";
        browseAndOpen(ids, shown, true);
    }

    void browseAll() {
        int ids[MAX_ID];
        int n = titleTree.inorder(ids);                  // TREE traversal = A to Z
        cout << "\n----- ALL MOVIES (A-Z) -----\n";
        browseAndOpen(ids, n, true);
    }

    // shows search results sorted by year (newest first) using insertion sort
    void showSearchResults(ScoredMovie results[], int n) {
        if (n == 0) {
            cout << "  No movies matched your search.\n";
            return;
        }
        insertionSort(results, n);
        int ids[MAX_ID];
        for (int i = 0; i < n; i++) ids[i] = results[i].id;
        cout << "\n  " << n << " result(s), newest first:\n";
        browseAndOpen(ids, n, true);
    }

    void searchMenu() {
        cout << "\n----- SEARCH -----\n";
        cout << "  1. By title\n  2. By genre\n  3. By release year\n  4. By director\n  0. Back\n";
        int choice = readInt("Choose: ", 0, 4);
        if (choice == 0) return;
        ScoredMovie results[MAX_ID];
        int n = 0;
        if (choice == 3) {
            int year = readInt("Enter year: ", 1888, 2100);
            for (int i = 0; i < movieCount; i++) {
                if (movies[i].year == year) {
                    results[n].id = movies[i].id;
                    results[n].score = movies[i].year;
                    n++;
                }
            }
        } else {
            string query = readLine("Search text: ");
            if (query == "") {
                cout << "  Nothing typed.\n";
                return;
            }
            if (choice == 1) {                            // exact title? use the TREE first
                int exact = titleTree.search(query);
                if (exact != -1) cout << "  Exact title found with the tree search!\n";
            }
            for (int i = 0; i < movieCount; i++) {        // LINEAR SEARCH for partial matches
                bool match = false;
                if (choice == 1) match = containsText(movies[i].title, query);
                if (choice == 2) match = containsText(movies[i].genre, query);
                if (choice == 4) match = containsText(movies[i].director, query);
                if (match) {
                    results[n].id = movies[i].id;
                    results[n].score = movies[i].year;
                    n++;
                }
            }
        }
        showSearchResults(results, n);
    }

    void showWatchlist() {
        int ids[MAX_ID];
        int n = currentUser->watchlist.toArray(ids, MAX_ID);   // linked list -> array
        cout << "\n----- MY WATCHLIST (" << n << ") -----\n";
        if (n == 0) cout << "  Your watchlist is empty. Open a movie and press 4 to add it.\n";
        browseAndOpen(ids, n, true);
    }

    void showRecentlyViewed() {
        int ids[STACK_CAPACITY];
        int n = currentUser->recentlyViewed.toArray(ids);      // top of stack first
        cout << "\n----- RECENTLY VIEWED (newest first) -----\n";
        if (n == 0) cout << "  You have not opened any movie in this session.\n";
        browseAndOpen(ids, n, true);
    }

    void showHistory() {
        int old[MAX_ID];
        int n = currentUser->history.toArray(old, MAX_ID);     // oldest first
        int ids[MAX_ID];
        for (int i = 0; i < n; i++) ids[i] = old[n - 1 - i];   // reverse: newest first
        cout << "\n----- RECOMMENDATION HISTORY (newest first) -----\n";
        if (n == 0) cout << "  No recommendations yet. Open 'Recommended for you' first.\n";
        browseAndOpen(ids, n, true);
    }

    // lets the user pick up to 3 genres and one language
    void chooseGenres(User* u) {
        string genres[MAX_LIST];
        int gc = collectDistinct(true, genres);
        u->genreCount = 0;
        cout << "\nPick up to 3 favourite genres:\n";
        for (int i = 0; i < gc; i++) cout << "  " << (i + 1) << ". " << genres[i] << "\n";
        while (u->genreCount < 3) {
            int pick = readInt("Genre number (0 = finish): ", 0, gc);
            if (pick == 0) {
                if (u->genreCount == 0) {
                    cout << "  Please pick at least one genre.\n";
                    continue;
                }
                break;
            }
            bool already = false;
            for (int i = 0; i < u->genreCount; i++) {
                if (u->favGenres[i] == genres[pick - 1]) already = true;
            }
            if (already) {
                cout << "  You already picked that one.\n";
            } else {
                u->favGenres[u->genreCount] = genres[pick - 1];
                u->genreCount++;
            }
        }
        string languages[MAX_LIST];
        int lc = collectDistinct(false, languages);
        cout << "\nPick your preferred language:\n";
        for (int i = 0; i < lc; i++) cout << "  " << (i + 1) << ". " << languages[i] << "\n";
        cout << "  0. No preference\n";
        int pick = readInt("Language number: ", 0, lc);
        u->language = (pick == 0) ? "Any" : languages[pick - 1];
    }

    void profileMenu() {
        while (true) {
            int rated = 0, liked = 0;                     // simple statistics
            for (int i = 1; i < MAX_ID; i++) {
                if (currentUser->myRating[i] > 0) rated++;
                if (currentUser->liked[i] == 1) liked++;
            }
            cout << "\n----- MY PROFILE -----\n";
            cout << "  Name     : " << currentUser->name << "\n";
            cout << "  Username : " << currentUser->username << "\n";
            cout << "  Email    : " << currentUser->email << "\n";
            cout << "  Genres   : ";
            for (int i = 0; i < currentUser->genreCount; i++) cout << currentUser->favGenres[i] << "  ";
            cout << "\n  Language : " << currentUser->language << "\n";
            cout << "  Liked: " << liked << "   Rated: " << rated
                 << "   Watchlist: " << currentUser->watchlist.getSize() << "\n";
            cout << "\n  1. Update preferences\n  2. Change password\n  0. Back\n";
            int choice = readInt("Choose: ", 0, 2);
            if (choice == 0) return;
            if (choice == 1) {
                chooseGenres(currentUser);
                saveAll();
                cout << "  Preferences updated! Your recommendations will change.\n";
            } else {
                string oldPass = readLine("Current password: ");
                if (oldPass != currentUser->password) {
                    cout << "  Wrong password.\n";
                } else {
                    string newPass = readClean("New password (min 4 chars): ");
                    if (newPass.length() < 4) {
                        cout << "  Too short.\n";
                    } else {
                        currentUser->password = newPass;
                        saveAll();
                        cout << "  Password changed.\n";
                    }
                }
            }
        }
    }

    void userMenu() {
        while (true) {
            cout << "\n=========== CINEMATCH - Welcome, " << currentUser->name << " ===========\n";
            cout << "  1. Recommended for you\n  2. Trending now\n  3. Top rated\n";
            cout << "  4. Browse all movies (A-Z)\n  5. Search\n  6. My watchlist\n";
            cout << "  7. Recently viewed\n  8. Recommendation history\n  9. My profile\n  0. Logout\n";
            int choice = readInt("Choose: ", 0, 9);
            if (choice == 0) {
                saveAll();
                cout << "  Logged out. See you soon!\n";
                return;
            }
            if (choice == 1) showHome();
            else if (choice == 2) showTrending();
            else if (choice == 3) showTopRated();
            else if (choice == 4) browseAll();
            else if (choice == 5) searchMenu();
            else if (choice == 6) showWatchlist();
            else if (choice == 7) showRecentlyViewed();
            else if (choice == 8) showHistory();
            else if (choice == 9) profileMenu();
        }
    }

    // ADMIN FEATURES 

    void adminViewUsers() {
        User* all[MAX_USERS];
        int total = users.collect(all, MAX_USERS);
        cout << "\n----- REGISTERED USERS (" << total << ") -----\n";
        for (int i = 0; i < total; i++) {
            cout << "  " << left << setw(14) << all[i]->username << setw(24) << all[i]->name
                 << setw(28) << all[i]->email << (all[i]->isAdmin ? "[admin]" : "") << right << "\n";
        }
    }

    void adminDeleteUser() {
        string username = readLine("Username to delete: ");
        User* u = users.find(username);
        if (u == nullptr) {
            cout << "  No such user.\n";
        } else if (u->isAdmin) {
            cout << "  Admin accounts cannot be deleted.\n";
        } else if (readYesNo("Really delete " + u->username + "?")) {
            users.remove(username);
            saveAll();
            cout << "  User deleted.\n";
        }
    }

    void adminAddMovie() {
        if (movieCount >= MAX_ID - 1) {
            cout << "  The movie list is full.\n";
            return;
        }
        int newId = (movieCount == 0) ? 1 : movies[movieCount - 1].id + 1;   // next free id
        if (newId >= MAX_ID) {
            cout << "  No free movie id left.\n";
            return;
        }
        Movie m;
        m.id = newId;
        m.title = readClean("Title: ");
        m.year = readInt("Release year: ", 1888, 2100);
        m.genre = readClean("Genre: ");
        m.language = readClean("Language: ");
        m.director = readClean("Director: ");
        m.description = readClean("Short description: ");
        m.popularity = 10;                              // new movies start with a small popularity
        movies[movieCount] = m;                         // append (ids stay sorted)
        movieCount++;
        rebuildStructures();
        saveAll();
        cout << "  Movie added with ID " << newId << ".\n";
    }

    void adminUpdateMovie() {
        int id = readInt("Movie ID to update: ", 1, MAX_ID - 1);
        int idx = findMovieIndex(id);
        if (idx == -1) {
            cout << "  No movie with that ID.\n";
            return;
        }
        movies[idx].printDetails();
        cout << "  1.Title 2.Year 3.Genre 4.Language 5.Director 6.Description 7.Popularity 0.Cancel\n";
        int choice = readInt("Field to change: ", 0, 7);
        if (choice == 0) return;
        if (choice == 1) movies[idx].title = readClean("New title: ");
        if (choice == 2) movies[idx].year = readInt("New year: ", 1888, 2100);
        if (choice == 3) movies[idx].genre = readClean("New genre: ");
        if (choice == 4) movies[idx].language = readClean("New language: ");
        if (choice == 5) movies[idx].director = readClean("New director: ");
        if (choice == 6) movies[idx].description = readClean("New description: ");
        if (choice == 7) movies[idx].popularity = readInt("New popularity (0-500): ", 0, 500);
        rebuildStructures();                            // title/genre may have changed
        saveAll();
        cout << "  Movie updated.\n";
    }

    void adminDeleteMovie() {
        int id = readInt("Movie ID to delete: ", 1, MAX_ID - 1);
        int idx = findMovieIndex(id);
        if (idx == -1) {
            cout << "  No movie with that ID.\n";
            return;
        }
        if (!readYesNo("Delete '" + movies[idx].title + "'?")) return;
        for (int i = idx; i < movieCount - 1; i++) {    // shift the array left to close the gap
            movies[i] = movies[i + 1];
        }
        movieCount--;
        User* all[MAX_USERS];                           // clean every user's data about this movie
        int total = users.collect(all, MAX_USERS);
        for (int i = 0; i < total; i++) {
            all[i]->liked[id] = 0;
            all[i]->myRating[id] = 0;
            all[i]->watchlist.removeId(id);
            all[i]->history.removeId(id);
            all[i]->recentlyViewed.removeId(id);
        }
        rebuildStructures();
        saveAll();
        cout << "  Movie deleted.\n";
    }

    void adminMovieStats() {
        ScoredMovie list[MAX_ID];
        for (int i = 0; i < movieCount; i++) {
            list[i].id = movies[i].id;
            list[i].score = movies[i].popularity;
        }
        mergeSort(list, 0, movieCount - 1);
        cout << "\n----- MOVIES BY POPULARITY (with ratings) -----\n";
        for (int i = 0; i < movieCount; i++) {
            int idx = findMovieIndex(list[i].id);
            movies[idx].printRow();
            cout << "          popularity: " << movies[idx].popularity
                 << "   votes: " << movies[idx].votes << "\n";
        }
    }

    void adminMenu() {
        while (true) {
            cout << "\n=========== ADMIN PANEL ===========\n";
            cout << "  1. View users\n  2. Delete a user\n  3. Add movie\n  4. Update movie\n";
            cout << "  5. Delete movie\n  6. Ratings & popularity report\n  0. Logout\n";
            int choice = readInt("Choose: ", 0, 6);
            if (choice == 0) return;
            if (choice == 1) adminViewUsers();
            else if (choice == 2) adminDeleteUser();
            else if (choice == 3) adminAddMovie();
            else if (choice == 4) adminUpdateMovie();
            else if (choice == 5) adminDeleteMovie();
            else if (choice == 6) adminMovieStats();
        }
    }

    // LOGIN / REGISTER 

    bool emailTaken(const string& email) const {        // linear search over all users
        User* all[MAX_USERS];
        int total = users.collect(all, MAX_USERS);
        for (int i = 0; i < total; i++) {
            if (toLower(all[i]->email) == toLower(email)) return true;
        }
        return false;
    }

    void registerUser() {
        cout << "\n----- CREATE ACCOUNT -----\n";
        if (users.getCount() >= MAX_USERS) {
            cout << "  Sorry, the system is full.\n";
            return;
        }
        string name = readClean("Full name: ");
        string email = readClean("Email: ");
        if (email.find('@') == string::npos || email.find('.') == string::npos) {
            cout << "  That does not look like a valid email.\n";
            return;
        }
        if (emailTaken(email)) {
            cout << "  This email is already registered.\n";
            return;
        }
        string username = readClean("Username (no spaces): ");
        if (username.find(' ') != string::npos) {
            cout << "  Username cannot contain spaces.\n";
            return;
        }
        if (users.find(username) != nullptr) {          // hash table lookup
            cout << "  This username is already taken.\n";
            return;
        }
        string password = readClean("Password (min 4 characters): ");
        if (password.length() < 4) {
            cout << "  Password is too short.\n";
            return;
        }
        User* u = new User();
        u->name = name;
        u->email = email;
        u->username = username;
        u->password = password;
        chooseGenres(u);                                // onboarding screen
        users.insert(u);                                // hash table insert
        saveAll();
        cout << "\n  Account created! You can log in now.\n";
    }

    void login() {
        cout << "\n----- LOGIN -----\n";
        string username = readLine("Username: ");
        string password = readLine("Password: ");
        User* u = users.find(username);
        if (u == nullptr || u->password != password) {
            cout << "  Wrong username or password.\n";
            return;
        }
        currentUser = u;
        if (u->isAdmin) adminMenu();
        else userMenu();
        currentUser = nullptr;
        saveAll();
    }

    void forgotPassword() {
        cout << "\n----- RECOVER PASSWORD -----\n";
        string username = readLine("Username: ");
        string email = readLine("Registered email: ");
        User* u = users.find(username);
        if (u == nullptr || toLower(u->email) != toLower(email)) {
            cout << "  Username and email do not match.\n";
            return;
        }
        string newPass = readClean("New password (min 4 characters): ");
        if (newPass.length() < 4) {
            cout << "  Password is too short.\n";
            return;
        }
        u->password = newPass;
        saveAll();
        cout << "  Password reset. You can log in now.\n";
    }

public:
    MovieApp() {                                        // constructor: load everything
        movieCount = 0;
        currentUser = nullptr;
        loadMovies();
        rebuildStructures();
        loadUsers();
        ensureAdminExists();
    }

    void run() {                                        // main loop of the program
        while (true) {
            cout << "\n=====================================\n";
            cout << "   CINEMATCH - Movie Recommendations\n";
            cout << "=====================================\n";
            cout << "  1. Login\n  2. Register\n  3. Forgot password\n  4. Exit\n";
            int choice = readInt("Choose: ", 1, 4);
            if (choice == 1) login();
            else if (choice == 2) registerUser();
            else if (choice == 3) forgotPassword();
            else {
                saveAll();
                cout << "Goodbye!\n";
                return;
            }
        }
    }
};

int main() {
    MovieApp app;                                       // creates the app and loads the files
    app.run();                                          // start the menu loop
    return 0;
}
