#include "MyHashTable.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;


/**
 * @brief Berechnet den Hash-Wert eines gegebenen Schlüssels (String) mithilfe der DJB2-Hashfunktion.
 *
 * @param key Der Schlüssel, der gehasht werden soll.
 * @return Der berechnete Hash-Wert modulo der Tabellengröße.
 */
unsigned int MyHashTable::hash(const std::string& key) const {
    // DJB2 Variante
    unsigned int h = 5381;
    for (char c : key) {
        h = ((h << 5) + h) + c; // h * 33 + c
    }
    return h % table.size();
}

/**
 * @brief Vergrößert die Hash-Tabelle und führt ein Rehashing aller existierenden Einträge durch.
 *
 * Diese Methode wird aufgerufen, wenn maxLoadFactor überschritten wird.
 */
void MyHashTable::rehash() {
    // Neue tabelle, nächstgrößere Primzahl nach der doppelten grösse der aktuellen größe
    int sizeneu = getNextPrime(table.size() * 2);

    // Alte Tabelle sichern
    std::vector<Entry> alteTabelle = table;

    // erstellen einer neuen Tablle mit der neuen Grösse
    table = std::vector<Entry>(sizeneu);
    eintrag = 0;  // Einträge werden neu gezählt beim Einfügen

    // Einträge aus der alten Tabelle übernehmen
    for (const Entry& e : alteTabelle) {
        if (e.occupied) {
            insert(e.acc);  // Einfügen mit neuer Größe & Hash-Funktion
        }
    }
}


/**
 * @brief Fügt einen neuen Account in die Hash-Tabelle ein.
 *
 * Je nach gewählter Kollisionsbehandlungsstrategie (linear, quadratisch oder doppeltes Hashing)
 * wird ein freier Platz gesucht. Falls maxLoadFactor überschritten ist, wird vor dem Einfügen rehashed.
 *
 * @param acc Der einzufügende Account.
 */
void MyHashTable::insert(const Account& acc) {
    if ((double)(eintrag + 1) / table.size() > maxLoadFactor) {
        rehash();
    }

    std::string key = acc.website;
    int hashIndex = hash(key);
    int i = 0;

    while (true) {
        int index = (hashIndex + i) % table.size();  // linear sondieren
        if (!table[index].occupied) {
            table[index].acc = acc;
            table[index].occupied = true;
            eintrag++;
            return;
        }
        i++;
    }
}

/**
 * @brief Überprüft Login-Daten (Website, Benutzername und Passwort-Hash).
 *
 * Durchsucht die Hash-Tabelle nach einem passenden Eintrag und vergleicht den Passwort-Hash.
 *
 * @param website Die Website des Accounts.
 * @param username Der Benutzername.
 * @param passwordHash Der gehashte Wert des Passworts.
 * @return true, wenn die Login-Daten gültig sind, sonst false.
 */
bool MyHashTable::login(const std::string& website, const std::string& username, const std::string& passwordHash) const {
    int baseIndex = hash(website);  // hier soll die  soStartposition berechnet werden 
    int position = 0;

    // Solange wir noch innerhalb der Tabellengröße suchen
    while (position < static_cast<int>(table.size())) {
        int jetzigesslot = (baseIndex + position ) % table.size();
        const Entry& currentEntry = table[jetzigesslot];

        // Wenn das aktuelle Slot leer ist, bedeutet der Account wurde nicht gefunden 
        if (!currentEntry.occupied) {
            return false;
        }

        // prüfen wir hier , ob alle Daten übereinstimmen
        if (currentEntry.acc.website == website &&
            currentEntry.acc.username == username &&
            currentEntry.acc.passwordHash == passwordHash) {
            return true;  // Gültiger Login
        }

        // Nächste Position prüfen
        position++;
    }

    // Kein gültiger Eintrag gefunden
    return false;
}


/**
 * @brief Gibt alle gespeicherten Einträge (Website + Benutzername) auf der Konsole aus.
 */
void MyHashTable::listEntries() const {
    std::cout << "--- Gespeicherte Einträge ---" << std::endl;
    for (size_t i = 0; i < table.size(); i++) {
        if ( table[i].occupied ) {
            const Account& acc = table[i].acc;
            std::cout << " Website: " << acc.website
                << " | Benutzername: " << acc.username << std::endl;
        }
    }
}


/**
 * @brief Bestimmt die nächstgrößere Primzahl nach einer gegebenen Zahl.
 *
 * @param x Startwert für die Suche.
 * @return Die nächstgrößere Primzahl.
 */
int MyHashTable::getNextPrime(int x)
{
    x = x + 1;
    bool found = true;
    while (true)
    {
        found = true;
        for (int i = 2; i <= sqrt(x); i++)
        {
            if (x % i == 0)
            {
                found = false;
                break;
            }
        }
        if (found)
        {
            return x;
        }
        x += 1;
    }
}

/**
 * @brief Bestimmt die nächstkleinere Primzahl vor einer gegebenen Zahl.
 *
 * @param x Startwert für die Suche.
 * @return Die nächstkleinere Primzahl.
 */
int MyHashTable::getLastPrime(int x)
{
    x = x - 1;
    bool found = true;
    while (true)
    {
        found = true;
        for (int i = 2; i <= sqrt(x); i++)
        {
            if (x % i == 0)
            {
                found = false;
                break;
            }
        }
        if (found)
        {
            return x;
        }
        x -= 1;
    }
}

