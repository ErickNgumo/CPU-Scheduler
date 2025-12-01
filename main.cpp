#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    string name;
    int burst;
    int remaining;
    int arrival;
};

int main() {
    vector<Process> processes = {
        {"P1", 7, 7, 1},
        {"P2", 5, 5, 2},
        {"P3", 6, 6, 9},
        {"P4", 5, 5, 12}
    };

    queue<Process> readyQueue;

    int quantum = 3;
    int currentTime = 0;
    int maxTime = 100;

    bool processRunning = false;
    Process currentProcess;      // this holds the process currently running
    int timeUsedThisQuantum = 0; // tracks runtime inside the time slice

    while (currentTime < maxTime) {

        // 1. Add processes that arrive at this moment
        for (const Process& p : processes) {
            if (p.arrival == currentTime) {
                readyQueue.push(p);
                cout << "Time " << currentTime 
                     << ": " << p.name << " arrived" << endl;
            }
        }

        // 2. If no process is running, attempt to fetch from queue
        if (!processRunning) {
            if (readyQueue.empty()) {
                cout << "Time " << currentTime << ": CPU idle" << endl;
                currentTime++;
                continue;
            }

            // fetch process
            currentProcess = readyQueue.front();
            readyQueue.pop();

            processRunning = true;
            timeUsedThisQuantum = 0;

            cout << "Time " << currentTime 
                 << ": Running " << currentProcess.name << endl;
        }

        // 3. Execute one time unit of the current process
        currentProcess.remaining--;
        timeUsedThisQuantum++;

        // 4. Check if the process completed
        if (currentProcess.remaining == 0) {
            cout << "Time " << currentTime + 1 
                 << ": " << currentProcess.name << " completed" << endl;

            processRunning = false;
        }

        // 5. Quantum expires, preempt the process
        else if (timeUsedThisQuantum == quantum) {
            cout << "Time " << currentTime + 1 
                 << ": Quantum expired for " << currentProcess.name 
                 << ", remaining = " << currentProcess.remaining << endl;

            // push back into queue
            readyQueue.push(currentProcess);

            processRunning = false;
        }

        currentTime++;
    }

    return 0;
}
