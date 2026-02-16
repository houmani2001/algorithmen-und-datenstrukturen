// ADS Praktikum 1.1 Printer
// Name: Mohamed Houmani
#include <iostream>
#include <queue>
#include "job.h"
#include "printer.h"
int Job::count = 0;

Printer::Printer(int size)
{
    queueSize = size;
}

bool Printer::addNewJob(const Job& job)
{
    if (jobs.size() == queueSize)
        return false;
    std::cout << "Added job in the queue: " << job;
    jobs.push(job);
    return true;
}

void Printer::startPrinting()
{
    while (not jobs.empty())
    {
        std::cout << "Processing job: " << jobs.front();
        jobs.pop();
    }
}



