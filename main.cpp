/*-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
This program is created to help us understand how scheduling algorithm works in C++. The Programming is inspired by the understanding of each algorithms probided by the instructors slides on scheduling algorithms.
Name: Suchith Chandan Reddy Pinreddy
Course: CS 4352-002
R#: R11704958
--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
//libraries
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
#include <algorithm>
#include <queue>
#include <thread>
//creating the files
ofstream fcfsfile("fcfs.out");
ofstream rr40file("rr_40.out");
ofstream rr10file("rr_10.out");
ofstream spnfile("spn.out");
ofstream srtfile("srt.out");
ofstream hrrnfile("hrrn.out");
ofstream feedbackfile("feedback.out");
//class structures to store data from file
class data_storage {
public:
  std::string name;
  int arrival_time;
  int service_time;
  int remaining_time;
  float ratio;
  int level; //queue level
};
/*------------------------------------------------------------------------------------------
  FunctionName: fcfs
  Purpose: a function to perform First Come - First serve scheduling algorithm and write it in
  respective .out file
  Type: void
  Parameters: vector<data_storage>
  ------------------------------------------------------------------------------------------*/

void fcfs(vector<data_storage> array) {
  int time = 0; //time
  queue<data_storage> ready_queue; //queue that stores data
  for (int i = 0; i < array.size(); i++) {
    ready_queue.push(array[i]); //pushing
  }
  while (!ready_queue.empty()) {
    if (ready_queue.front().service_time > 0) {
      ready_queue.front().service_time = ready_queue.front().service_time - 1;//decrementing time as we it goes 
      if (time % 10 == 0) {
        fcfsfile << ready_queue.front().name << endl; //write in file
      }
    } else {
      ready_queue.pop(); //poping
    }
    time++; //increment of time
  }
  fcfsfile.close(); //close file
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: rr_10
  Purpose: a function to perform round-robin scheduling algorithm when time quantum is 10 and write it
  in respective .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void rr_10(vector<data_storage> array) {
  queue<data_storage> ready_queue; //queue
  int time = 0; //start time
  int tq = 10; //time quantum
  int end_interval = 0; //end time
  int flag = 0; //track array
  data_storage item; //object
  for (int i = 0; i < array.size(); i++) { //putting all the data which has 0 in arrival time
    if (array[i].arrival_time == 0) {
      ready_queue.push(array[i]);
      flag = i;
    }
  }
  while (!ready_queue.empty() || flag < array.size() - 1) {
    if (!ready_queue.empty()) {
      item = ready_queue.front();
      ready_queue.pop();
      ;
      if (item.service_time <= tq) { //service time less than time quantum

        end_interval = time + item.service_time;
        for (int i = 0; i < item.service_time; i += 10) {
          rr10file << item.name << endl; //writing
        }
      } else {
        end_interval = time + tq;
        item.service_time -= tq;
        item.remaining_time = item.service_time;
        for (int i = 0; i < tq; i += 10) {
          rr10file << item.name << endl; //writing
        }
      }
      for (int i = flag; i < array.size(); i++) { //check for new data during the time intervals
        if (array[i].arrival_time > time &&
            array[i].arrival_time <= end_interval) {
          ready_queue.push(array[i]);
          flag = i;
        }
      }
      time = end_interval;
      if (item.remaining_time > 0) { //if remaining time 
        item.remaining_time = item.remaining_time - tq;
        ready_queue.push(item);
      }
    } else { //if there is idle time situation **not necessary**
      rr10file << "--" << endl;
      flag++;
      if (array[flag].arrival_time == array[flag + 1].arrival_time) {
        for (int i = flag; i < array.size(); i++) {
          if (array[i].arrival_time == array[flag].arrival_time) {
            ready_queue.push(array[i]);
            flag++;
          }
        }
      } else {
        ready_queue.push(array[flag]);
      }
      time = array[flag].arrival_time;
    }
  }
  rr10file.close();
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: rr_40
  Purpose: a function to perform round-robin scheduling algorithm when time quantum is 40 and write it
  in respective .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void rr_40(vector<data_storage> array) {
  queue<data_storage> ready_queue; //queue
  int time = 0; //start time
  int tq = 40; //time quantumn
  int end_interval = 0; //end time
  int flag = 0; //track array
  data_storage item; //object
  for (int i = 0; i < array.size(); i++) { //putting data which has arrival time of 0
    if (array[i].arrival_time == 0) {
      ready_queue.push(array[i]);
      flag = i;
    }
  }
  while (!ready_queue.empty() || flag < array.size() - 1) {
    if (!ready_queue.empty()) {
      item = ready_queue.front(); //first element of queue
      ready_queue.pop();
      if (item.service_time <= tq) { //if time quantumn is bigger than the burst time
        end_interval = time + item.service_time;
        for (int i = 0; i < item.service_time; i += 10) {
          rr40file << item.name << endl;
        }
      } else { //when time quantum is smaller than the process's burst time
        end_interval = time + tq;
        item.service_time -= tq;
        item.remaining_time = item.service_time;
        for (int i = 0; i < tq; i += 10) {
          rr40file << item.name << endl;
        }
      }
      for (int i = flag; i < array.size(); i++) { //if new process is available
        if (array[i].arrival_time > time &&
            array[i].arrival_time <= end_interval) {
          ready_queue.push(array[i]);
          flag = i;
        }
      }
      time = end_interval;
      if (item.remaining_time > 0) { //if there is time remaining for the process after time quantum
        item.remaining_time = item.remaining_time - tq;
        ready_queue.push(item);
      }
    } else { //if there idle time **not required**
      rr40file << "--" << endl;
      flag++;
      if (array[flag].arrival_time == array[flag + 1].arrival_time) {
        for (int i = flag; i < array.size(); i++) {
          if (array[i].arrival_time == array[flag].arrival_time) {
            ready_queue.push(array[i]);
            flag++;
          }
        }
      } else {
        ready_queue.push(array[flag]);
      }
      time = array[flag].arrival_time;
    }
  }
  rr40file.close();
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: spn
  Purpose: a function to perform Shortest Process Next scheduling algorithm and write it in respective 
  .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void spn(vector<data_storage> array) {
  queue<data_storage> ready_queue; //queue
  int time = 0; //start time
  int flag = 0; //track array
  data_storage item; //object
  for (int i = 0; i < array.size(); i++) { //pushing array which has arrival time = 0
    if (array[i].arrival_time == 0) {
      ready_queue.push(array[i]);
      flag = i;
    }
  }
  //sorting the data based on service time of processes
  vector<data_storage> temp;
  while (!ready_queue.empty()) {
    temp.push_back(ready_queue.front());
    ready_queue.pop();
  }
  std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
    return a.service_time < b.service_time;
  });
  for (int i = 0; i < temp.size(); i++) {
    ready_queue.push(temp[i]);
  }
  //To check other processes
  while (!ready_queue.empty() || flag < array.size() - 1) { 
    if (!ready_queue.empty()) {
      item = ready_queue.front();
      for (int i = 0; i < ready_queue.front().service_time; i += 10) {//writting file
        if (ready_queue.front().service_time > 0) {
          spnfile << ready_queue.front().name << endl;
        }
      }
      ready_queue.pop();
      int end_interval = item.service_time + time; //end time
      for (int i = flag + 1; i < array.size(); i++) { //searching of process in between the burst time of another process
        if (array[i].arrival_time <= end_interval) {
          ready_queue.push(array[i]);
          flag = i;
        }
      }
      //sorting based on service time
      vector<data_storage> temp;
      while (!ready_queue.empty()) {
        temp.push_back(ready_queue.front());
        ready_queue.pop();
      }
      std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
        return a.service_time < b.service_time;
      });
      for (int i = 0; i < temp.size(); i++) {
        ready_queue.push(temp[i]);
      }
      time = end_interval;
    } else { //if there was idle time between processes **Not Necessary**
      spnfile << "--" << endl;
      flag++;
      if (array[flag].arrival_time == array[flag + 1].arrival_time) {
        for (int i = flag; i < array.size(); i++) {
          if (array[i].arrival_time == array[flag].arrival_time) {
            ready_queue.push(array[i]);
            flag++;
          }
        }
        vector<data_storage> temp;
        while (!ready_queue.empty()) {
          temp.push_back(ready_queue.front());
          ready_queue.pop();
        }
        std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
          return a.service_time < b.service_time;
        });
        for (int i = 0; i < temp.size(); i++) {
          ready_queue.push(temp[i]);
        }
      } else {
        ready_queue.push(array[flag]);
      }
      time = array[flag].arrival_time;
    }
  }
  spnfile.close();
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: srt
  Purpose: a function to perform Shortest Remaining time scheduling algorithm  and write it in respective 
  .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void srt(vector<data_storage> array) {
  queue<data_storage> ready_queue; //queue
  int time = 0; //start time
  int end_interval = 0; //end time
  int flag = 0; //tracking array
  data_storage item; //object
  for (int i = 0; i < array.size(); i++) { //enqueuing initial process into the queue which has arrival time of 0
    array[i].remaining_time = array[i].service_time; //making remaining time of each process to be service time of its process
    if (array[i].arrival_time == 0) {
     // cout<<array[i].name<<endl;
      ready_queue.push(array[i]);
      flag = i;
    }
  }
  //sorting based remaining time
  vector<data_storage> temp;
  while (!ready_queue.empty()) {
    temp.push_back(ready_queue.front());
    ready_queue.pop();
  }
  std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
    return a.remaining_time < b.remaining_time;
  });
  for (int i = 0; i < temp.size(); i++) {
    //cout<<temp[i].name<<endl;
    ready_queue.push(temp[i]);
  }
  //processing other processes
  while(!ready_queue.empty()){
    item = ready_queue.front();
    item.remaining_time--; //decrement of remaining time
    ready_queue.pop();
    if(end_interval%10==0){ //writie every 10ms
      //cout<<item.name<<endl;
      srtfile<<item.name<<endl;
    }
    time = end_interval;
    end_interval++;
    if(item.remaining_time>0){ //remaining time of process exists
      ready_queue.push(item);
    }
    for(int i = flag; i<array.size(); i++){ //check for processes that meant to be started during other processes were running
      if(array[i].arrival_time > time && array[i].arrival_time <= end_interval){
        ready_queue.push(array[i]);
        flag = i;
      
      }
    }
    //sorting based on remaining time
  vector<data_storage> temp;
  while (!ready_queue.empty()) {
    temp.push_back(ready_queue.front());
    ready_queue.pop();
  }
  std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
    return a.remaining_time < b.remaining_time;
  });
  for (int i = 0; i < temp.size(); i++) {
    //cout<<temp[i].name<<endl;
    ready_queue.push(temp[i]);
  }
  }
  srtfile.close();
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: hrrn
  Purpose: a function to perform Highest Response Ratio scheduling algorithm and write it in respective 
  .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void hrrn(vector<data_storage> array) {
  queue<data_storage> ready_queue; //queue
  int time = 0; //start time
  int flag = 0; //track array
  int end_interval = 0; //end time
  int testing = 0; //miscellaneous
  data_storage item; //object
  for (int i = 0; i < array.size(); i++) { //processing all process with arrival time of 0
    if (array[i].arrival_time == 0) {
      ready_queue.push(array[i]);
      flag = i;
    }
  }
  //sorting based on ratio
  vector<data_storage> temp;
  while (!ready_queue.empty()) {
    //ratio calculator
    ready_queue.front().ratio = ((((float)end_interval - (float) ready_queue.front().arrival_time) +
                            (float)ready_queue.front().service_time) /
                           (float)ready_queue.front().service_time);
    //cout<<ready_queue.front().ratio<<endl;
    temp.push_back(ready_queue.front());
    ready_queue.pop();
  }
  std::sort(temp.begin(), temp.end(),
            [](data_storage a, data_storage b) { return a.ratio > b.ratio; });
  for (int i = 0; i < temp.size(); i++) {
    ready_queue.push(temp[i]);
  }
  //processing other process into the queue
  while (!ready_queue.empty() || flag < array.size() - 1) {
    if (!ready_queue.empty()) {
      item = ready_queue.front();
      //writing
      for (int i = 0; i < ready_queue.front().service_time; i += 10) {
        if (ready_queue.front().service_time > 0) {
          hrrnfile << ready_queue.front().name<< endl;
        }
      }
      ready_queue.pop();
      int end_interval = item.service_time + time;
      for (int i = flag + 1; i < array.size(); i++) { //searching any processes that started when other processes were running
        if (array[i].arrival_time <= end_interval) {
          ready_queue.push(array[i]);
          flag = i;
        }
      }
      //sorting based on ratio
      vector<data_storage> temp;
      while (!ready_queue.empty()) {
        //ratio calculator
        ready_queue.front().ratio = ((((float)end_interval - (float) ready_queue.front().arrival_time) +
                            (float)ready_queue.front().service_time) /
                           (float)ready_queue.front().service_time);
        temp.push_back(ready_queue.front());
        ready_queue.pop();
      }
      std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
        return a.ratio > b.ratio;
      });
      for (int i = 0; i < temp.size(); i++) {
        ready_queue.push(temp[i]);
      }
      time = end_interval;
    } else { //when there exists an idle time between processes **Not necessary**
      hrrnfile << "--" << endl;
      flag++;
      testing = 0;
      time = array[flag].arrival_time;
      end_interval = time;
      if (array[flag].arrival_time == array[flag + 1].arrival_time) {
        for (int i = flag; i < array.size(); i++) {
          if (array[i].arrival_time == array[flag].arrival_time) {
            ready_queue.push(array[i]);
            testing++;
          }
        }
        flag += testing - 1;
        vector<data_storage> temp;
        while (!ready_queue.empty()) {
          ready_queue.front().ratio = (((end_interval - ready_queue.front().arrival_time) +
                                  ready_queue.front().service_time) /
                                 ready_queue.front().service_time);
          temp.push_back(ready_queue.front());
          ready_queue.pop();
        }
        std::sort(temp.begin(), temp.end(), [](data_storage a, data_storage b) {
          return a.ratio > b.ratio;
        });
        for (int i = 0; i < temp.size(); i++) {
          ready_queue.push(temp[i]);
        }
      } else {
        ready_queue.push(array[flag]);
      }
    }
  }
  hrrnfile.close();
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: checkqueues
  Purpose: a function to check if each queues inside the vector of queues are empty or not for feedback 
  scheduling algorithm.
  Type: bool
  Parameters: vector<queue<data_storage>>
  --------------------------------------------------------------------------------------------------------*/

bool checkqueues(vector<queue<data_storage>> queues) {
  for (int i = 0; i < queues.size(); i++) {
    if (!queues[i].empty()) {
      return true;
    }
  }
  return false;
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: queuelevel
  Purpose: a function to check which next possible queue is not empty and will return that.
  Type: int
  Parameters: vector<queue<data_storage>>
  --------------------------------------------------------------------------------------------------------*/

int queuelevel(vector<queue<data_storage>> queues) {
  int level;
  for (int i = 0; i < queues.size(); i++) {
    if (!queues[i].empty()) {
      level = i; //determining the nearest level of queue that has process
      return level;
    }
  }
  return -1;
}
/*-------------------------------------------------------------------------------------------------------
  FunctionName: feedback
  Purpose: a function to perform Feedback scheduling algorithm in which time quantum is 10 and write it in 
  respective .out file.
  Type: void
  Parameters: vector<data_storage>
  --------------------------------------------------------------------------------------------------------*/

void feedback(vector<data_storage> array) {
  vector<queue<data_storage>> listofqueues; //array of queues
  int time = 0; //starttime
  int tq = 10; //time quantum
  int end_interval = 0; //end time
  int flag = 0; //tracking array
  data_storage item; //object
  int level = 0; //level of queues
  for (int i = 0; i < array.size(); i++) { //enqueuing process with arrival time of 0
    if (array[i].arrival_time == 0) {
      if (level >= 0 && level < listofqueues.size()) {
        array[i].level = 0;
        listofqueues[array[i].level].push(array[i]);
      } else {
        listofqueues.push_back(queue<data_storage>());
        array[i].level = level;
        listofqueues[level].push(array[i]);
        flag = i;
      }
    }
  }
  //processing other processes
  while (checkqueues(listofqueues)) { 
    if (checkqueues(listofqueues)) {
      item = listofqueues[level].front();
      if (item.service_time <= tq) { //service time less than time quantum
        end_interval = time + item.service_time;
        for (int i = 0; i < item.service_time; i += 10) {
          feedbackfile << item.name << endl;
        }
      } else { //service time greater than time quantum
        end_interval = time + tq;
        item.service_time -= tq;
        item.remaining_time = item.service_time;
        for (int i = 0; i < tq; i += 10) { //writing
          feedbackfile << item.name << endl;
        }
      }
      listofqueues[level].pop();
      //searching for other processes that might started during other processes burst time
      for (int i = flag; i < array.size(); i++) {
        if (array[i].arrival_time > time &&
            array[i].arrival_time <= end_interval) {
          array[i].level += 1;
          listofqueues[0].push(array[i]);
          flag = i;
        }
      }
    }
    time = end_interval;
    if (item.remaining_time > 0) { //process that have remaining time existing
      item.remaining_time = item.remaining_time - tq;
      item.level += 1; 
      //moving to next level of the array of queues
      if (listofqueues.size() <= item.level) {
        listofqueues.push_back(queue<data_storage>());
      }
      listofqueues[item.level].push(item);
    }
    level = queuelevel(listofqueues);
  }
  feedbackfile.close();
}
/*----------------------------------------------------------------------------------------------------------------------------------------------*/
/* main driver */
int main(int argc, char *argv[]) {
  //queue<data_storage> array;
  vector<data_storage> array;
  string name; //process name
  int arrival_time;
  int service_time;
  ifstream input(argv[1]);
  while (input >> name >> arrival_time >> service_time) {
    array.push_back({name, arrival_time, service_time, 0, 0, -1});
    //array.push({name, arrival_time, service_time});
  }
  input.close();
  //srt(test);
  std::thread fcfsalgo(fcfs, array);
  std::thread rr_10algo(rr_10, array);
  std::thread rr_40algo(rr_40, array);
  std::thread spnalgo(spn, array);
  std::thread srtalgo(srt, array);
  std::thread hrrnalgo(hrrn, array);
  std::thread feedbackalgo(feedback, array);
  fcfsalgo.join();
  rr_10algo.join();
  rr_40algo.join();
  spnalgo.join();
  srtalgo.join();
  hrrnalgo.join();
  feedbackalgo.join();
  //hrrn(test);
}
