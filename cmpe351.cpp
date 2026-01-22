/* This is code developed by <Ibtissame Arrassi 22326185> */
#include <iostream>  
#include<iomanip>
#include<fstream>
#include <cstring>

using namespace std;
// process struct for the linked list 
struct Process {
   int burst;
   int priority;
   int arrival;
   int queue;
   int waiting;
   bool scheduled;
   Process* next;
};

 //Read input and build linked list
 Process* readInput(const char* filename){
 ifstream in (filename);
if(!in.is_open())return nullptr;
Process* head= nullptr;
Process* tail= nullptr;
int burst,priority,arrival,queue;
char c1,c2,c3;
 while (in>>burst>>c1>>priority>>c2>>arrival>>c3>>queue){
Process* newProcess= new Process{burst,priority,arrival,queue,-1,false,nullptr};
if(!head) head=newProcess;
else tail-> next=newProcess;
tail=newProcess;
                    }
in.close();
return head;
               }

//  I make a copy  of the linked list to run the algorithms separately 
Process* deepCopy(Process* head){
if (!head)return nullptr;
Process* newHead= new Process(*head);
Process* currNew=newHead;
for(Process* p=head -> next;p;p=p->next){
currNew-> next=new Process(*p);
currNew= currNew -> next;
                }

currNew-> next=nullptr;
return newHead;
            }

//Reset all process scheduled and waiting time 
void resetProcesses(Process* head,int queueID){
for(Process* p= head;p;p =p->next){
if(p-> queue==queueID){
 p-> waiting =-1;p-> scheduled=false;
        }
         }
            }
                
// Count processes with this queueID
int countQueue(Process* head,int queueID){
int count=0;
for(Process* p=head;p;p=p->next){
if(p-> queue==queueID){count++;
            }
                }
return count;
                 }
                    
// get max queue ID
int maxQueueID(Process* head){
int maxid=-1;
for(Process* p=head;p;p=p->next)
if (p-> queue>maxid)maxid=p->queue;
return maxid;
    }
                
// First come first serve function
// selection done by scanning the linked list 
 void runFCFS(Process* head,int queueID,ostream& out){
int count= countQueue(head,queueID);
if(count==0){
    out<< queueID<<":1:0.00\n";
    return; 
}
// Reset waiting and scheduled process
resetProcesses(head,queueID);
int completed=0,currentTime=0,totalWaiting=0;
// loop until all processes in the queue are scheduled 
while (completed < count){
int minArrival=-1;
Process* next =nullptr;
  // I use for loop to find the next process with the earliest arrival                
for(Process*p=head;p;p=p->next){
if(p-> queue==queueID && !p-> scheduled){
if (minArrival==-1|| p-> arrival<minArrival){
 minArrival=p-> arrival;
next=p;
        }
         }
          }
 if(!next) break;
 // if the CPU is idle 
if(currentTime< next-> arrival){
currentTime= next -> arrival;
}
next -> waiting = currentTime-next-> arrival;
 totalWaiting += next->waiting;
 currentTime += next-> burst;
next-> scheduled =true;
completed++;
             
                }
// print the output
out << queueID<<":1";
for(Process* p=head;p;p=p->next){
 if(p->queue==queueID){
out <<":"<<p->waiting;
                }
                    }
double awt=count >0 ?(double)totalWaiting/ count:0.0;
out<<":"<<fixed<<setprecision(2)<<awt<<endl;
            
        }
                        
// SJF function  (non-premptive)
// selection done by using a linear scan of the linked list
void runSJF(Process* head,int queueID,ostream& out){
int count=countQueue(head,queueID);
if (count==0){
    out<<queueID<<":2:0.00\n";
    return;
}
resetProcesses(head,queueID);
 int completed=0,currentTime=0,totalWaiting=0;
while(completed < count){
Process* best=nullptr;
int minburst=-1;
for(Process* p=head;p;p=p-> next){
if(p-> queue==queueID && !p->scheduled &&p->arrival<=currentTime){
if(minburst==-1|| p-> burst<minburst){
minburst=p-> burst;
best=p;
    }
        }
            }
                            
//if no process arrived , it moves time forward
if(!best){
 currentTime++;
continue;
        }
// calculating waiting time
best-> waiting=currentTime -best->arrival;
totalWaiting +=best-> waiting ;
currentTime +=best->burst;
best-> scheduled=true;
completed++;
         }
// printing the output
out<<queueID<<":2";
for(Process* p=head;p;p=p->next){
if(p-> queue==queueID){
out<<":"<<p->waiting ;
    }
        }
double awt= static_cast<double>(static_cast<int>((totalWaiting/static_cast<double>(count))*100))/100.0;
out<<":"<<fixed<<setprecision(2)<<awt<<endl;

    }
                    
// priority scheduling function(non-premptive)
// Here we select the process with hight priority
void runPriority(Process* head, int queueID,ostream& out){
int count =countQueue(head,queueID);
if (count==0){
out<<queueID<<":3:0.00\n";
    return;
}
resetProcesses(head,queueID);
int completed=0,currentTime=0,totalWaiting=0;
 while (completed< count){
 Process* best=nullptr;
int minpri=-1;
//Find the process with highest priority among the arrived processes
for(Process* p=head;p;p=p->next){
if(p-> queue==queueID && !p->scheduled && p->arrival<=currentTime){
if(minpri==-1||p-> priority<minpri){
 minpri=p-> priority;
best=p;
        }
            }
              }
// if no process is ready , we move time forward
 if(!best){
 currentTime++;
continue;
         }
best -> waiting = currentTime - best-> arrival;
 totalWaiting += best -> waiting;
currentTime += best -> burst;
best -> scheduled =true;
completed++;}
// print the output
out<<queueID<<":3";
for(Process* p=head;p;p=p->next){
if(p-> queue==queueID){
out<<":"<<p->waiting;
            }
             }
double awt=count>0 ? (double)totalWaiting/ count:0;
out << ":"<<fixed<<setprecision(2)<<awt<<endl;
                        
    }


//free all memeory used by linked list 
void freeList(Process* head){
while(head){
Process* next=head->next;
delete head;
head=next;
         }
          }

// main function reads inputs and runs all scheduling algorithms for each queue
// And then writes the results to the output file 
int main( int argc,char * argv[]){
 if (argc != 3){
return 0;

         }


Process* original =readInput(argv[1]);
if(!original){

return 0;
        }
ofstream out(argv[2]);
if(!out.is_open()){
freeList(original);
return 0;
          }
int maxQID =maxQueueID(original);
for(int q =0;q<=maxQID;q++){
//Run all algorithms for each queue
Process* fcfs =deepCopy(original);
runFCFS(fcfs,q,out);
freeList(fcfs);
Process* sjf= deepCopy(original);
runSJF(sjf,q,out);
freeList(sjf);
Process* pri= deepCopy(original);
runPriority(pri,q,out);
freeList(pri);
            }
freeList(original);
out.close();
return 0;
           }




                
    

       
        