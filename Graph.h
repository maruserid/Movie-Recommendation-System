// Graph.h - graph of movies (adjacency MATRIX)
// Two movies are connected by an edge if they share the same genre OR the same director.
// BFS (Breadth First Search) then finds "movies similar to this one".
#ifndef GRAPH_H
#define GRAPH_H

#include "Movie.h"

class Graph {
private:
    bool adj[MAX_ID][MAX_ID];           // adj[a][b] is true if movie a and movie b are connected

public:
    Graph() {                           // constructor
        clear();                        // start with no edges
    }

    void clear() {                      // remove all edges
        for (int i = 0; i < MAX_ID; i++) {
            for (int j = 0; j < MAX_ID; j++) {
                adj[i][j] = false;
            }
        }
    }

    void addEdge(int a, int b) {        // connect two movies (undirected, so both directions)
        adj[a][b] = true;
        adj[b][a] = true;
    }

    bool isConnected(int a, int b) const {         // are they directly connected?
        return adj[a][b];
    }

    // BFS from 'start'. Stores found movie ids in result[] and their distance in distance[].
    // maxDepth = how many steps away we are allowed to go. Returns how many movies were found.
    int bfs(int start, int result[], int distance[], int maxResults, int maxDepth) const {
        bool visited[MAX_ID];           // remembers which movies we already reached
        int dist[MAX_ID];               // distance (steps) from the start movie
        int line[MAX_ID];               // the BFS queue, built with an array
        for (int i = 0; i < MAX_ID; i++) {         // nothing visited at the beginning
            visited[i] = false;
            dist[i] = 0;
        }
        int head = 0;                   // index of the next item to take out of the queue
        int tail = 0;                   // index where the next item will be put in
        int found = 0;                  // how many results we have stored

        line[tail] = start;             // put the start movie in the queue
        tail++;
        visited[start] = true;          // mark it as visited
        dist[start] = 0;                // it is 0 steps away from itself

        while (head < tail) {           // repeat while the queue is not empty
            int current = line[head];   // take the first movie out of the queue
            head++;
            if (dist[current] >= maxDepth) continue;   // too far: do not explore further
            for (int next = 1; next < MAX_ID; next++) {   // look at all possible neighbours
                if (adj[current][next] && !visited[next]) {   // connected and not seen before
                    visited[next] = true;       // mark visited
                    dist[next] = dist[current] + 1;   // one step further than current
                    line[tail] = next;          // add it to the queue
                    tail++;
                    if (found < maxResults) {   // store it as a result
                        result[found] = next;
                        distance[found] = dist[next];
                        found++;
                    }
                }
            }
        }
        return found;                   // number of similar movies found
    }
};

#endif
