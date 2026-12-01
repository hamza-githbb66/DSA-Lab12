
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Adding edges in both directions for undirected graph
void addEdge(vector<vector<int>>& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// Displaying adjacency list
void printGraph(vector<vector<int>>& adj) {
    cout << "\nAdjacency List:" << endl;

    for (int i = 0; i < adj.size(); i++) {
        cout << i << " -> ";

        for (int j = 0; j < adj[i].size(); j++) {
            cout << adj[i][j] << " ";
        }

        cout << endl;
    }
}

// Performing BFS using queue
void BFS(vector<vector<int>>& adj, int start) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;

    // Marking starting vertex as visited
    visited[start] = true;
    q.push(start);

    cout << "\nBFS Traversal: ";

    while (!q.empty()) {
        // Taking the front vertex from queue
        int current = q.front();
        q.pop();

        cout << current << " ";

        // Visiting all unvisited neighbours
        for (int neighbour : adj[current]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

    cout << endl;
}

// Performing DFS using recursion
void DFS(vector<vector<int>>& adj, int current,
         vector<bool>& visited) {

    // Marking and printing current vertex
    visited[current] = true;
    cout << current << " ";

    // Recursively visiting unvisited neighbours
    for (int neighbour : adj[current]) {
        if (!visited[neighbour]) {
            DFS(adj, neighbour, visited);
        }
    }
}

// Detecting cycle using DFS and parent tracking
bool cycleDFS(vector<vector<int>>& adj, int current,
              int parent, vector<bool>& visited) {

    visited[current] = true;

    for (int neighbour : adj[current]) {

        // Exploring unvisited neighbour
        if (!visited[neighbour]) {
            if (cycleDFS(adj, neighbour, current, visited)) {
                return true;
            }
        }

        // Detecting visited neighbour other than parent
        else if (neighbour != parent) {
            return true;
        }
    }

    return false;
}

// Checking all components for cycle detection
bool hasCycle(vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);

    for (int i = 0; i < adj.size(); i++) {
        if (!visited[i]) {
            if (cycleDFS(adj, i, -1, visited)) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    int N, E, u, v, start;

    // Taking number of vertices and edges
    cout << "Enter number of vertices: ";
    cin >> N;

    cout << "Enter number of edges: ";
    cin >> E;

    if (N <= 0 || E < 0) {
        cout << "Invalid graph size." << endl;
        return 0;
    }

    // Creating adjacency list for N vertices
    vector<vector<int>> adj(N);

    // Taking edges from user
    cout << "\nEnter edges (u v):" << endl;

    for (int i = 0; i < E; i++) {
        cin >> u >> v;

        // Checking valid vertex numbers
        if (u < 0 || u >= N || v < 0 || v >= N) {
            cout << "Invalid edge. Enter again." << endl;
            i--;
            continue;
        }

        addEdge(adj, u, v);
    }

    // Displaying constructed graph
    printGraph(adj);

    // Taking starting vertex
    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= N) {
        cout << "Invalid starting vertex." << endl;
        return 0;
    }

    // Performing BFS traversal
    BFS(adj, start);

    // Creating separate visited vector for DFS
    vector<bool> visited(N, false);

    cout << "DFS Traversal: ";
    DFS(adj, start, visited);
    cout << endl;

    // Checking whether graph contains a cycle
    if (hasCycle(adj)) {
        cout << "\nCycle Detected in Graph" << endl;
    }
    else {
        cout << "\nNo Cycle Found in Graph" << endl;
    }

    return 0;
}
