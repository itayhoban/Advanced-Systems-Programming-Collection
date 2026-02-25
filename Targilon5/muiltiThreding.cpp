#include <iostream> 
#include <thread>
#include <mutex>
#include <unistd.h>

using namespace std;

mutex mutex1;
// Counter definition.
int counter = 0;

void foo() {
    sleep(5);
    //Adding a mutex to the critical code section.
    lock_guard<mutex> guard(mutex1);
    counter++;
    cout << counter << endl; 
} 
           
int main() { 
    thread threads[20];  

    for (int i = 0; i < 20; i++){        
        threads[i] = thread(foo);    
    }    

    for (int i = 0; i < 20; i++){        
        threads[i].join();    
    }    
}