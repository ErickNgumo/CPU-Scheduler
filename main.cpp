#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

struct Process {
    string name; //name of the process
    int burst; //time needed to run a process
    int remaining; //run time remaining
};

int main() {
    queue<Process> readyQueue;


    readyQueue.push({"P1",7,7});
    readyQueue.push({"P2",6,6});
    readyQueue.push({"P3",5,5});

    int currentTime = 0;
    int quantumTime = 3;
    while (!readyQueue.empty()){
        Process p = readyQueue.front();        
        readyQueue.pop();
        
        cout << "Time: " << currentTime << " Running Process " << p.name << endl;
        
        int runTime = min(quantumTime, p.remaining); //pick the least time
        p.remaining -= runTime; //Calculate the remaining time
        currentTime += runTime; //Update current time
        
        if (p.remaining > 0) {
            cout << "Process " << p.name << " not finished, ---remaining time: " << p.remaining << endl;
            
            //Push the remaining process back to the queue
            readyQueue.push({p});
        } 
        else if (p.remaining == 0) {
            cout << "Process " << p.name << " completed" << endl;           

        }        
    }
    std::cout << "CPU idle at time " << currentTime << std::endl;
    return 0;
 };



