// ADS Praktikum 1.1 Printer
// Name: Mohamed Houmani
#pragma once
#include <queue>

/**
 * Klasse zur Verwaltung der Druckauftr?ge mit Warteschlangenlogik.
 */
class Printer
{
    std::queue<Job, std::vector<Job>> jobs; ///< Warteschlange f?r die Druckauftr?ge
    int queueSize;        ///< Maximale Gr??e der Warteschlange
public:
    /**
     * Konstruktor der Printer-Klasse.
     *
     * @param size Maximale Anzahl der Druckauftr?ge in der Warteschlange
     */
    Printer(int size);

    /**
     * F?gt einen neuen Druckauftrag zur Warteschlange hinzu.
     *
     * @param job Der hinzuzuf?gende Druckauftrag
     * @return true, wenn der Auftrag erfolgreich hinzugef?gt wurde, false wenn die Queue voll ist
     */
    bool addNewJob(const Job& job);

    /**
     * Beginnt mit dem Abarbeiten der Druckauftr?ge.
     */
    void startPrinting();
};
