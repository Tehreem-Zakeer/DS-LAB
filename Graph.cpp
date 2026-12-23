#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <typename U, typename V>
class graph 
{
private:
    vector<U> vertices;
    vector<vector<pair<int, V>>> adj;

    int get_index(U label) 
    {
        for (int i = 0; i < vertices.size(); ++i)
        {
            if (vertices[i] == label)
                return i;
        }
        return vertices.size();
    }

public:
    graph(int n = 0) 
    {
        vertices.reserve(n);
        adj.reserve(n);
    }

    ~graph()
    {
        vertices.clear();
        adj.clear();
    }

    void add_vertex(U label)
    {
        if (get_index(label) == vertices.size())
        {
            vertices.push_back(label);
            adj.push_back({});
        }
    }

    void add_edge(pair<U, U> edge, V weight) 
    {
        int u = get_index(edge.first);
        int v = get_index(edge.second);
        if (u < vertices.size() && v < vertices.size())
        {
            adj[u].push_back({ v, weight });
            adj[v].push_back({ u, weight });
        }
    }

    vector<pair<U, V>> neighbors(U label) 
    {
        vector<pair<U, V>> nbr;
        int u = get_index(label);
        if (u < vertices.size()) {
            for (int i = 0; i < adj[u].size(); ++i)
            {
                int v = adj[u][i].first;
                V weight = adj[u][i].second;
                nbr.push_back({ vertices[v], weight });
            }
        }
        return nbr;
    }

    vector<pair<U, V>> operator[](U label)
    {
        return neighbors(label);
    }
};

int main() 
{
    graph<string, int> g(4);

    g.add_vertex("QAU");
    g.add_vertex("HEC");
    g.add_vertex("DAWN");
    g.add_vertex("CNN");

    g.add_edge({ "QAU", "HEC" }, 10);
    g.add_edge({ "DAWN", "QAU" }, 5);
    g.add_edge({ "DAWN", "HEC" }, 6);
    g.add_edge({ "DAWN", "CNN" }, 6);

    cout << "Using neighbors(): ";
    vector<pair<string, int>> a;
    a = g.neighbors("DAWN");
    for (int i = 0; i < a.size(); ++i)
        cout << "{" << a[i].first << ", " << a[i].second << "} ";
    cout << endl;

    cout << "Using []: ";
    vector<pair<string, int>> b;
    b = g["DAWN"];
    for (int i = 0; i < b.size(); ++i)
        cout << "{" << b[i].first << ", " << b[i].second << "} ";
    cout << endl;

    return 0;
}