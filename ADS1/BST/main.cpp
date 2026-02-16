#include "bst.h"
#include <iostream>
using namespace std;

void printen() {
    cout << "\n+++ BST Menü +++" << endl;
    cout << "1. Wert einfuegen" << endl;
    cout << "2. Wert suchen" << endl;
    cout << "3. Wert loeschen" << endl;
    cout << "4. Inorder-Ausgabe" << endl;
    cout << "5. Preorder-Ausgabe" << endl;
    cout << "6. Postorder-Ausgabe" << endl;
    cout << "7. Levelorder-Ausgabe" << endl;
    cout << "8. Programm beenden" << endl;
    cout << "Waehlen Sie eine Option: ";
}

int main() {
    bst test;
    int auswahl;
    int value;
    node* found = nullptr;  // Initialisierung von 'found'

    test.insert(40);
    test.insert(30);
    test.insert(80);

    test.insert(70);
    test.insert(90);
    test.insert(85);

    test.insert(95);
    test.insert(88);

    
   
    while (true) {
        printen();
        cin >> auswahl;

        switch (auswahl) {
        case 1: // Wert einfügen
            cout << "Geben Sie den Wert zum Einfuegen ein: ";
            cin >> value;
            test.insert(value);
            cout << "Wert " << value << " wurde eingefuegt." << endl;
            break;

        case 2: // Wert suchen
            cout << "Geben Sie den Wert zum Suchen ein: ";
            cin >> value;
            found = test.find(value);  // 'found' wird hier gesetzt
            cout << (found ? "Knoten gefunden." : "Knoten NICHT gefunden.") << endl;
            break;

        case 3: // Wert löschen
            cout << "Geben Sie den Wert zum Loeschen ein: ";
            cin >> value;
            test.deleteNode(value);
            cout << "Wert " << value << " wurde geloescht." << endl;
            break;

        case 4: // Inorder-Ausgabe
            cout << "Inorder-Ausgabe:" << endl;
            test.printInorder();
            break;

        case 5: // Preorder-Ausgabe
            cout << "Preorder-Ausgabe:" << endl;
            test.printPreorder();
            break;

        case 6: // Postorder-Ausgabe
            cout << "Postorder-Ausgabe:" << endl;
            test.printPostorder();
            break;

        case 7: // Levelorder-Ausgabe
            cout << "Levelorder-Ausgabe:" << endl;
            test.printLevelorder();
            break;

        case 8: // Programm beenden
            cout << "Programm wird beendet." << endl;
            return 0;

        default:
            cout << "Ungueltige Auswahl. Bitte waehlen Sie eine gueltige Option." << endl;
            break;
        }
    }

    return 0;
}
