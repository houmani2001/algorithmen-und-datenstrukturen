#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "EdgeWeightedGraph.h"
#include "EdgeWeightedDigraph.h"
#include "Graphsearch.h"
#include "PrimMST.h"
#include "KruskalMST.h"
#include "DijkstraSP.h"

void runTests();

// Hilfsfunktion: Adjazenzliste ausgeben
void printAdjList(const EdgeWeightedGraph& G) {
    int V = G.getV();
    // Für jeden Knoten v: verwandle v in Label 'A'+v
    for (int v = 0; v < V; ++v) {
        char label = static_cast<char>('A' + v);
        std::cout << label << " ";
        // alle adjazenten Kanten von v
        auto adj = G.getAdj(v);
        for (const auto& e : adj) {
            int w = e.other(v);
            char wlabel = static_cast<char>('A' + w);
            std::cout << "-> "
                << wlabel
                << " [" << e.weight() << "] ";
        }
        std::cout << "\n";
    }
}

// Hilfsfunktion für DFS-Besuchsreihenfolge
void dfsUtil(const EdgeWeightedGraph& G,
    int v,
    std::vector<bool>& marked,
    std::vector<int>& edgeTo,
    std::vector<int>& order)
{
    marked[v] = true;
    order.push_back(v);
    for (const Edge& e : G.getAdj(v)) {
        int w = e.other(v);
        if (!marked[w]) {
            edgeTo[w] = v;
            dfsUtil(G, w, marked, edgeTo, order);
        }
    }
}



int main() {
    runTests();

    EdgeWeightedGraph G(0);
    EdgeWeightedDigraph Gd(0);
    bool loadedU = false, loadedD = false;

    while (true) {
        std::cout << "\n************** GRAPHEN Algorithmen *****************\n"
            << "1) Ungerichteten Graph einlesen\n"
            << "2) Gerichteten Graph einlesen\n"
            << "3) Adjazenzliste ausgeben\n"
            << "4) Tiefensuche (DFS)\n"
            << "5) Breitensuche (BFS)\n"
            << "6) Prim-MST\n"
            << "7) Kruskal-MST\n"
            << "8) Dijkstra (kuerzeste Wege)\n"
            << "9) Kante hinzufuegen\n"
            << "10) Kante loeschen\n"
            << "0) Beenden\n"
            << "Ihre Wahl: ";
        int choice;
        if (!(std::cin >> choice)) break;

        switch (choice) {
        case 1: {
            std::string file;
            std::cout << "Dateiname fuer ungerichteten Graphen: ";
            std::cin >> file;
            G = EdgeWeightedGraph(file);
            loadedU = true;
            std::cout << "Ungerichteter Graph geladen (" << G.getV()
                << " Knoten, " << G.getE() << " Kanten)\n";
            break;
        }
        case 2: {
            std::string file;
            std::cout << "Dateiname fuer gerichteten Graphen: ";
            std::cin >> file;
            Gd = EdgeWeightedDigraph(file);
            loadedD = true;
            std::cout << "Gerichteter Graph geladen (" << Gd.getV()
                << " Knoten, " << Gd.getE() << " Kanten)\n";
            break;
        }
        case 3:
            if (!loadedU) {
                std::cout << "Bitte zuerst ungerichteten Graph einlesen (1).\n";
            }
            else {
                printAdjList(G);
            }
            break;

        case 4: { // Tiefensuche (DFS)
            if (!loadedU) {
                std::cout << "Bitte zuerst ungerichteten Graph einlesen (1).\n";
                break;
            }
            int s;
            std::cout << "Startknoten fuer DFS (0=A,1=B,...): ";
            std::cin >> s;
            int V = G.getV();

            // 1) DFS-Reihenfolge ermitteln
            std::vector<bool> markedOrd(V, false);
            std::vector<int>  edgeToOrd(V, -1);
            std::vector<int>  order;
            dfsUtil(G, s, markedOrd, edgeToOrd, order);

            // 2) Graphsearch::DFS füllt marked und edgeTo und liefert Connectivity
            std::vector<bool> marked(V);
            std::vector<int>  edgeTo(V);
            bool connected = Graphsearch::DFS(G, s, marked, edgeTo);

            // 3) Ausgabe
            std::cout << "\nTiefensuche (Depth-First-Search (DFS)) – Startknoten: "
                << static_cast<char>('A' + s) << "\n";
            std::cout << "Besuchsreihenfolge:\n ";
            for (int i = 0; i < (int)order.size(); i++) {
                if (i) std::cout << " -> ";
                std::cout << static_cast<char>('A' + order[i]);
            }

            std::cout << "\n\nEdgeTo_Array:\n";
            for (int v = 0; v < V;v++) {
                std::cout << " " << static_cast<char>('A' + v) << " -> ";
                if (v == s) std::cout << "-1 (Startknoten)\n";
                else        std::cout << static_cast<char>('A' + edgeTo[v]) << "\n";
            }

            std::cout << "\nMarked_Array:\n";
            for (int v = 0; v < V; v++) {
                std::cout << " " << static_cast<char>('A' + v)
                    << " -> " << (marked[v] ? "true" : "false")
                    << (v == s ? " (Startknoten)" : "") << "\n";
            }

            std::cout << "\nGraph ist "
                << (connected ? "zusammenhaengend\n" : "nicht zusammenhaengend\n");
            break;
        }

        case 5: { // Breitensuche (BFS)
            if (!loadedU) {
                std::cout << "Bitte zuerst ungerichteten Graph einlesen (1).\n";
                break;
            }
            int s;
            std::cout << "Startknoten fuer BFS (0=A,1=B,...): ";
            std::cin >> s;
            int V = G.getV();

            // 1) BFS-Reihenfolge ermitteln
            std::vector<bool> markedOrd(V, false);
            std::vector<int>  edgeToOrd(V, -1);
            std::vector<int>  order;
            std::queue<int>   q;
            markedOrd[s] = true;
            order.push_back(s);
            q.push(s);
            while (!q.empty()) {
                int v = q.front(); q.pop();
                for (const Edge& e : G.getAdj(v)) {
                    int w = e.other(v);
                    if (!markedOrd[w]) {
                        markedOrd[w] = true;
                        edgeToOrd[w] = v;
                        order.push_back(w);
                        q.push(w);
                    }
                }
            }

            // 2) Graphsearch::BFS füllt marked und edgeTo und liefert Connectivity
            std::vector<bool> marked(V);
            std::vector<int>  edgeTo(V);
            bool connected = Graphsearch::BFS(G, s, marked, edgeTo);

            // 3) Ausgabe
            std::cout << "\nBreitensuche (Breadth-First-Search (BFS)) – Startknoten: "
                << static_cast<char>('A' + s) << "\n";
            std::cout << "Besuchsreihenfolge:\n ";
            for (int i = 0; i < (int)order.size(); i++) {
                if (i) std::cout << " -> ";
                std::cout << static_cast<char>('A' + order[i]);
            }

            std::cout << "\n\nEdgeTo_Array:\n";
            for (int v = 0; v < V; v++) {
                std::cout << " " << static_cast<char>('A' + v) << " -> ";
                if (v == s) std::cout << "-1 (Startknoten)\n";
                else        std::cout << static_cast<char>('A' + edgeTo[v]) << "\n";
            }

            std::cout << "\nMarked_Array:\n";
            for (int v = 0; v < V; v++) {
                std::cout << " " << static_cast<char>('A' + v)
                    << " -> " << (marked[v] ? "true" : "false")
                    << (v == s ? " (Startknoten)" : "") << "\n";
            }

            std::cout << "\nGraph ist "
                << (connected ? "zusammenhaengend\n" : "nicht zusammenhaengend\n");
            break;
        }


        case 6: { // Prim-MST
            if (!loadedU) {
                std::cout << "Bitte zuerst ungerichteten Graph einlesen (1).\n";
                break;
            }

            // 1) Immer nach Startknoten fragen – kein Default bei leerer Eingabe
            int s;
            std::cout << "Startknoten fuer Prim (0=A, 1=B, …): ";
            std::cin >> s;

            // 2) MST berechnen
            PrimMST prim(G, s);
            double totalW = prim.weight();
            auto edges = prim.edges();
            int V = G.getV();

            // 3) Header
            std::cout << "\nMinimaler Spannbaum (MST) nach Prim:\n"
                << "Gewicht: " << std::fixed << std::setprecision(0)
                << totalW << "\n";

            // 4) Eltern-Beziehung ermitteln
            std::vector<int> parent(V, -1);
            parent[s] = -1;
            for (auto& e : edges) {
                int v = e.either(), w = e.other(v);
                if (parent[v] != -1 || v == s) {
                    if (parent[w] == -1) parent[w] = v;
                }
                else {
                    parent[v] = w;
                }
            }

            // 5) Children-Listen erzeugen
            std::vector<std::vector<std::pair<int, double>>> children(V);
            for (int v = 0; v < V; ++v) {
                int p = parent[v];
                if (p < 0) continue;
                double wt = 0;
                for (auto& e : edges) {
                    if ((e.either() == p && e.other(p) == v) ||
                        (e.either() == v && e.other(v) == p)) {
                        wt = e.weight();
                        break;
                    }
                }
                children[p].emplace_back(v, wt);
            }

            // 6) Ausgabe nur innerer Knoten
            std::cout << "Adjazenzliste:\n";
            for (int v = 0; v < V; ++v) {
                if (children[v].empty()) continue;
                std::cout << static_cast<char>('A' + v);
                std::sort(children[v].begin(), children[v].end(),
                    [](auto& a, auto& b) { return a.first < b.first; });
                for (auto& c : children[v]) {
                    std::cout << " -> "
                        << static_cast<char>('A' + c.first)
                        << " [" << std::fixed << std::setprecision(0)
                        << c.second << "]";
                }
                std::cout << "\n";
            }

            break;
        }









        case 7:
            if (!loadedU) { std::cout << "Graph fehlt.\n"; break; }
            {
                KruskalMST kr(G);
                auto mstEdges = kr.edges();
                std::cout << "Kruskal-MST total weight=" << kr.weight() << "\n";
                for (auto& e : mstEdges)
                    std::cout << e.either() << " - " << e.other(e.either())
                    << " (w=" << e.weight() << ")\n";
            }
            break;
        case 8: { // Dijkstra
            if (!loadedD) {
                std::cout << "Gerichteter Graph fehlt.\n";
                break;
            }

            int s, t;
            std::cout << "Start- und Zielknoten fuer Dijkstra (0=A,…): ";
            std::cin >> s >> t;

            DijkstraSP dsp(Gd, s);
            int V = Gd.getV();

            // 1) Kopfzeile
            std::cout << "\nKnoten i | ";
            for (int v = 0; v < V; ++v) {
                std::cout << static_cast<char>('A' + v) << " ";
            }
            std::cout << "\n--------";
            for (int v = 0; v < V; ++v) std::cout << "--";
            std::cout << "\n";

            // 2) edgeTo[i]
            std::cout << "edgeTo[i] | ";
            std::vector<char> pred(V, '-');
            for (int v = 0; v < V; v++) {
                if (v == s) continue;
                if (dsp.hasPathTo(v)) {
                    auto path = dsp.pathTo(v);
                    if (!path.empty()) {
                        pred[v] = static_cast<char>('A' + path.back().from());
                    }
                }
            }
            for (char c : pred) {
                std::cout << c << " ";
            }
            std::cout << "\n";

            // 3) distTo[i]
            std::cout << "distTo[i] | ";
            for (int v = 0; v < V; ++v) {
                double d = dsp.distTo(v);
                if (d == std::numeric_limits<double>::infinity()) {
                    std::cout << "∞ ";
                }
                else {
                    std::cout << d << " ";
                }
            }
            std::cout << "\n\n";

            // 4) Pfadausgabe
            std::cout << "Kuerzester Weg (Dijkstra):\n"
                << "Start: " << static_cast<char>('A' + s) << "\n"
                << "Ziel:  " << static_cast<char>('A' + t) << "\n";

            if (!dsp.hasPathTo(t)) {
                std::cout << "Kein Pfad von " << static_cast<char>('A' + s)
                    << " nach " << static_cast<char>('A' + t) << " vorhanden.\n";
                break;
            }

            auto fullPath = dsp.pathTo(t);
            std::cout << "Pfad:  ";
            for (int i = 0; i < (int)fullPath.size(); i++) {
                if (i) std::cout << " -> ";
                std::cout << static_cast<char>('A' + fullPath[i].from());
            }
            std::cout << " -> " << static_cast<char>('A' + fullPath.back().to()) << "\n";

            std::cout << "%Pfad: ";
            for (int i = 0; i < (int)fullPath.size(); i++) {
                auto& e = fullPath[i];
                std::cout << static_cast<char>('A' + e.from())
                    << " [" << e.weight() << "] -> ";
            }
            std::cout << static_cast<char>('A' + fullPath.back().to()) << "\n";

            std::cout << "Kosten: " << dsp.distTo(t) << "\n";
            break;
        }



        case 9:
            if (!loadedU) { std::cout << "Graph fehlt.\n"; break; }
            {
                int v, w; double wt;
                std::cout << "Kante hinzufuegen (v w gewicht): ";
                std::cin >> v >> w >> wt;
                G.add(Edge(v, w, wt));
                G.add(Edge(w, v, wt));  // da ungerichtet
                std::cout << "Kante eingefuegt\n";
            }
            break;
        case 10:
            if (!loadedU) { std::cout << "Graph fehlt.\n"; break; }
            {
                int v, w; double wt;
                std::cout << "Kante loeschen (v w gewicht): ";
                std::cin >> v >> w >> wt;
                bool ok1 = G.del_Edge(Edge(v, w, wt));
                bool ok2 = G.del_Edge(Edge(w, v, wt));
                std::cout << (ok1 && ok2 ? "Geloescht\n" : "Nicht gefunden\n");
            }
            break;
        case 0:
            std::cout << "Beende Programm.\n";
            return 0;
        default:
            std::cout << "Ungueltige Wahl\n";
        }
    }

    return 0;
}
