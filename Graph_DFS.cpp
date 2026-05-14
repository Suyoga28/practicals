#include <iostream>
#include <stack>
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
    stack<int> st;
    st.push(start);
    
    cout << "Parallel DFS Traversal: ";
    
    while (!st.empty()) {
        int node = st.top();
        st.pop();
        
        if (!visited[node]) {
            cout << node << " ";
            visited[node] = true;
            
            // comment
            #pragma omp parallel for
            for (int i = 0; i < degree[node]; i++) {
                int neighbor = graph[node][i];
                if (!visited[neighbor]) {
                    #pragma omp critical
                    st.push(neighbor);
                }
            }
        }
    }
    
    cout << endl;
    return 0;
}

//output graph tracing is continuous it does not choose path which will get terminate
// cause Push neighbors in parallel Like if the room has 4 doors, 4 different computer brains each go check one door Even if one hits a dead end, the others are still finding new hallways to explore!
