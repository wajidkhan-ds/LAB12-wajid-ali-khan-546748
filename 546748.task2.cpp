#include <iostream>
#include <vector>
using namespace std;

int n;
vector<vector<int> > adj;
int visited[100];

void showAdjList() {
    cout << "\n--- Adjacency List ---\n";
    for (int i = 0; i < n; i++) {
        cout << i << " : ";
        for (int j = 0; j < adj[i].size(); j++) {
            cout << adj[i][j] << " ";
        }
        cout << "\n";
    }
}

void doBFS(int start) {
    for (int i = 0; i < n; i++) visited[i] = 0;
    
    int q[100];
    int front = 0, rear = 0;
    
    visited[start] = 1;
    q[rear++] = start;
    
    cout << "\nBFS Traversal: ";
    while (front < rear) {
        int curr = q[front++];
        cout << curr << " ";
        
        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (visited[next] == 0) {
                visited[next] = 1;
                q[rear++] = next;
            }
        }
    }
    cout << "\n";
}

void doDFS(int curr) {
    visited[curr] = 1;
    cout << curr << " ";
    
    for (int i = 0; i < adj[curr].size(); i++) {
        int next = adj[curr][i];
        if (visited[next] == 0) {
            doDFS(next);
        }
    }
}

bool detectCycle(int curr, int parent) {
    visited[curr] = 1;
    
    for (int i = 0; i < adj[curr].size(); i++) {
        int next = adj[curr][i];
        
        if (visited[next] == 0) {
            if (detectCycle(next, curr)) {
                return true;
            }
        }
        else if (next != parent) {
            return true;
        }
    }
    return false;
}

int main() {
    int e, u, v, start;
    
    cout << "Enter number of vertices: ";
    cin >> n;
    
    adj.resize(n);
    
    cout << "Enter number of edges: ";
    cin >> e;
    
    cout << "Enter the edges (u v):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u].push_back(v);
            if (u != v) {
                adj[v].push_back(u);
            }
        } else {
            cout << "Invalid edge (" << u << ", " << v << "). Skipping.\n";
        }
    }
    
    showAdjList();
    
    cout << "\nEnter starting vertex: ";
    cin >> start;
    
    if (start < 0 || start >= n) {
        cout << "Invalid starting vertex! Exiting.\n";
        return 0;
    }
    
    doBFS(start);
    
    for (int i = 0; i < n; i++) visited[i] = 0;
    cout << "DFS Traversal: ";
    doDFS(start);
    cout << "\n";
    
    for (int i = 0; i < n; i++) visited[i] = 0;
    bool hasCycle = false;
    
    for (int i = 0; i < n; i++) {
        if (visited[i] == 0) {
            if (detectCycle(i, -1)) {
                hasCycle = true;
                break;
            }
        }
    }
    
    if (hasCycle) {
        cout << "\nResult: Cycle Detected in Graph\n";
    } else {
        cout << "\nResult: No Cycle Found in Graph\n";
    }
    
    return 0;
}