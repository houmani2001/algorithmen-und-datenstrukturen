#include "PrimMST.h"
#include <functional> // für std::greater

/**
 * Erstellt einen MST zum Graph G mit dem Prim-Algorithmus
 *
 * \param[in]  G  Kantengewichteter Graph
 * \param[in]  s  Startknoten
 */
PrimMST::PrimMST(EdgeWeightedGraph G, int s)
{
    int V = G.getV();
    // Initialisiere alle Knoten als unmarkiert
    marked.assign(V, false);

    // Besuche Startknoten und füge seine Kanten in pq
    visit(G, s);

    // Solange pq nicht leer, kleinste Kante herausnehmen …
    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();

        int v = e.either();
        int w = e.other(v);

        // … und nur wenn beide Enden nicht bereits im MST sind …
        if (marked[v] && marked[w]) continue;

        // … füge Kante zum MST hinzu …
        mst.push_back(e);

        // … und besuche den neu hinzukommenden Knoten
        if (!marked[v]) visit(G, v);
        if (!marked[w]) visit(G, w);
    }
}

/**
 * Markiert Knoten v in G und fügt alle ausgehenden Kanten zu unmarkierten
 * Nachbarn in die Priority Queue ein.
 *
 * \param[in]  G  Kantengewichteter Graph
 * \param[in]  v  Knoten im Graph G
 */
void PrimMST::visit(EdgeWeightedGraph G, int v)
{
    marked[v] = true;
    auto edges = G.getAdj(v);  // alle Kanten von v

    for (const Edge& e : edges) {
        int w = e.other(v);
        if (!marked[w]) {
            pq.push(e);
        }
    }
}

/**
 * Gibt alle Kanten vom berechneten MST zurück
 */
std::vector<Edge> PrimMST::edges() const
{
    return mst;
}

/**
 * Berechnet die Summe aller Gewichte im MST und gibt sie zurück
 */
double PrimMST::weight() const
{
    double total = 0.0;
    for (const Edge& e : mst) {
        total += e.weight();
    }
    return total;
}
