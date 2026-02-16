#pragma once
#include "EdgeWeightedDigraph.h"
#include "EdgeWeightedGraph.h"
#include <queue>
#include <iostream>

namespace Graphsearch {

    // Rekursive Hilfsfunktion
    void DFS_recursive(const EdgeWeightedGraph& G, int v,
        std::vector<bool>& marked,
        std::vector<int>& edgeTo)
    {
        marked[v] = true;
        // für jede Kante e=(v–w)
        for (const Edge& e : G.getAdj(v)) {
            int w = e.other(v);
            if (!marked[w]) {
                edgeTo[w] = v;
                DFS_recursive(G, w, marked, edgeTo);
            }
        }
    }

    // Starterfunktion: löscht marked/edgeTo, ruft rekursiv und liefert Connectivity
    bool DFS(const EdgeWeightedGraph& G, int s,
        std::vector<bool>& marked,
        std::vector<int>& edgeTo)
    {
        int V = G.getV();
        marked.assign(V, false);
        edgeTo.assign(V, -1);

        DFS_recursive(G, s, marked, edgeTo);

        // Graph zusammenhängend genau dann, wenn alle visited sind
        for (bool m : marked)
            if (!m) return false;
        return true;
    }

    // Iterative Breitensuche
    bool BFS(const EdgeWeightedGraph& G, int s,
        std::vector<bool>& marked,
        std::vector<int>& edgeTo)
    {
        int V = G.getV();
        marked.assign(V, false);
        edgeTo.assign(V, -1);

        std::queue<int> q;
        marked[s] = true;
        q.push(s);

        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge& e : G.getAdj(v)) {
                int w = e.other(v);
                if (!marked[w]) {
                    marked[w] = true;
                    edgeTo[w] = v;
                    q.push(w);
                }
            }
        }

        // Connectivity prüfen
        for (bool m : marked)
            if (!m) return false;
        return true;
    }

} // namespace Graphsearch

