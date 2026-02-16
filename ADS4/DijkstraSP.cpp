#include <cassert>
#include <limits>
#include <algorithm>
#include "DijkstraSP.h"

namespace {
    // Wir nutzen infinity(), weil Dijkstra nur mit nicht-negativen Gewichten arbeitet
    constexpr double INF = std::numeric_limits<double>::infinity();
}

DijkstraSP::DijkstraSP(EdgeWeightedDigraph G, int s)
{
    int V = G.getV();
    // Alle Distanzen auf ∞ initialisieren
    distToVect.assign(V, INF);

    // Startknoten validieren und dist=0
    assert(s >= 0 && s < V);
    distToVect[s] = 0.0;
    pq.push(s, 0.0);

    // Hauptschleife
    while (!pq.empty()) {
        int v = pq.pop_top();
        relax(G, v);
    }
}

void DijkstraSP::relax(EdgeWeightedDigraph G, int v)
{
    // Für jede ausgehende gerichtete Kante e von v
    auto edges = G.getAdj(v);
    for (const DirectedEdge& e : edges) {
        int w = e.to();
        double newDist = distToVect[v] + e.weight();
        if (distToVect[w] > newDist) {
            distToVect[w] = newDist;
            edgeTo[w] = e;
            if (pq.contains(w))
                pq.change(w, newDist);
            else
                pq.push(w, newDist);
        }
    }
}

double DijkstraSP::distTo(int v) const
{
    return distToVect[v];
}

bool DijkstraSP::hasPathTo(int v) const
{
    return distToVect[v] < INF;
}

std::vector<DirectedEdge> DijkstraSP::pathTo(int v)
{
    if (!hasPathTo(v))
        return {};

    // Rückwärts sammeln
    std::vector<DirectedEdge> rev;
    for (int x = v; distToVect[x] != 0.0; x = edgeTo[x].from()) {
        rev.push_back(edgeTo[x]);
    }
    // In richtige Reihenfolge umdrehen
    std::reverse(rev.begin(), rev.end());
    return rev;
}
