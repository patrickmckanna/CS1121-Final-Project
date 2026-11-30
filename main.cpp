#include <iostream>
#include <string>
using namespace std;

struct Job
{
    int job_ID;
    string shoot_name;
    string status;
};

struct EditingQueue
{
    int job_ids[10]{};
    int front = 0;
    int count = 0;
};

Job* addJob(Job job_array[], int job_ID, string shoot_name, string status)
{

    if(job_ID <= 0)
    {
        return nullptr;
    }

    int index = job_ID % 10;

    for(int checked = 0; checked < 10; checked++)
    {
        if(job_array[index].job_ID == job_ID)
        {
            return nullptr;
        }
        
        if(job_array[index].job_ID == 0)
        {
            job_array[index] = {job_ID, shoot_name, status};
            return &job_array[index];
        }

        index = (index + 1) % 10;
    }
    
    return nullptr;
}

Job* findJob(Job job_array[], int job_ID)
{
        if(job_ID <= 0)
    {
        return nullptr;
    }

    int index = job_ID % 10;

    for(int checked = 0; checked < 10; checked++)
    {
        if(job_array[index].job_ID == job_ID)
        {
            return &job_array[index];
        }
        
        if(job_array[index].job_ID == 0)
        {
            return nullptr;
        }

        index = (index + 1) % 10;
    }
    
    return nullptr;
}

bool enqueue(EditingQueue&queue, int job_ID)
{
    if(queue.count == 10)
    {
        return false;
    }
    
    else
    {
        int index = (queue.front + queue.count) % 10;
        queue.job_ids[index] = job_ID;
        queue.count++;
        return true;
    }
}

int main()
{
    EditingQueue queue;
    
    Job job_array[10]{};
       

    if (addJob(job_array, 19, "Test Shoot", "Pending") != nullptr)
    {
        if (enqueue(queue, 19))
        {
            cout << queue.job_ids[queue.front] << '\n';
            cout << queue.count << '\n';
        }
    } 
}