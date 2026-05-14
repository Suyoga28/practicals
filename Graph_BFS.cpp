#include <iostream>
#include <queue>
#include <omp.h>
using namespace std;

int main() {
    int nodes, edges, start;
    cout << "Enter No of Node,Edges,and start node:";
    cin >> nodes >> edges >> start;
    
    // Create adjacency list
    int graph[100][100] = {0};    //Who is connected to whom?
    int degree[100] = {0};       //how many friends each place has
    
    cout << "Enter Pair of edges:\n";
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        graph[u][degree[u]++] = v;
        graph[v][degree[v]++] = u;
    }
    
    bool visited[100] = {false};
    queue<int> q;
    q.push(start);
    visited[start] = true;
    
    cout << "Parallel BFS Traversal: ";
    
    while (!q.empty()) {
        int size = q.size();
        
        #pragma omp parallel for
        for (int i = 0; i < size; i++) {
            int node;
            
            #pragma omp critical
            {
                node = q.front();
                q.pop();
                cout << node << " ";
            }
            
            for (int j = 0; j < degree[node]; j++) {
                int neighbor = graph[node][j];
                if (!visited[neighbor]) {
                    #pragma omp critical
                    {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
        }
    }
    
    cout << endl;
    return 0;
}
