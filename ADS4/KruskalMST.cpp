#include "KruskalMST.h"
#include <queue>      // für std::priority_queue
#include <vector>     // für std::vector
#include <functional> // für std::greater

/**
 * Erstellt einen MST zum Graph G mit dem Kruskal-Algorithmus
 */
KruskalMST::KruskalMST(EdgeWeightedGraph G)
{
    // 1) Baum-IDs initialisieren
    treeID.resize(G.getV());
    for (int i = 0; i < G.getV(); ++i) {
        treeID[i] = i;
    }

    // 2) Alle Kanten in eine Min-Heap (Priority Queue) einfüllen
    std::priority_queue<
        Edge,
        std::vector<Edge>,
        std::greater<Edge>
    > pq;

    std::vector<Edge> allEdges = G.edges();  // liefert alle Kanten von G
    for (int i = 0; i < static_cast<int>(allEdges.size()); ++i) {
        pq.push(allEdges[i]);
    }

    // 3) Solange PQ nicht leer …
    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();

        int v = e.either();
        int w = e.other(v);

        // … und nur wenn v und w in unterschiedlichen Bäumen:
        if (treeID[v] != treeID[w]) {
            // 4) Kante zum MST hinzufügen
            mst.push_back(e);

            // 5) Baum-ID von w und allen, die w teilen, auf die von v setzen
            int oldID = treeID[w];
            int newID = treeID[v];
            for (int i = 0; i < G.getV(); ++i) {
                if (treeID[i] == oldID) {
                    treeID[i] = newID;
                }
            }
        }
    }
}

/**
 * Gibt alle Kanten des berechneten MST zurück
 */
std::vector<Edge> KruskalMST::edges() const
{
    return mst;
}

/**
 * Berechnet und gibt die Summe der Gewichte im MST zurück
 */
double KruskalMST::weight() const
{
    double total = 0.0;
    for (const Edge& e : mst) {
        total += e.weight();
    }
    return total;
}
