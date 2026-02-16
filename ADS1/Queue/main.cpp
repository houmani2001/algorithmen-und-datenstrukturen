// ADS Praktikum 1.1 Printer
// Name: Mohamed Houmani
#include "job.h"
#include "printer.h"

int main()
{
    Printer printer(5);
    printer.addNewJob(Job("Alice", 4));
    printer.addNewJob(Job("Bob", 2));
    printer.addNewJob(Job("Charlie", 6));
    printer.addNewJob(Job("Diana", 1));

    printer.startPrinting();
}
