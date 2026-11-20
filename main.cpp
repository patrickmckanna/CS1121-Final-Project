#include <iostream>
#include <string>
using namespace std;

struct Job
{
    int job_ID;
    string shoot_name;
    string status;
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
            return nullptr
        }

        index = (index + 1) % 10;
    }
    
    return nullptr;
}


int main()
{
    
    Job job_array[10] = {};

    addJob(job_array, 19, "Madalyn's Shoot", "Pending");

    for(int i = 0; i < 10; i++)
    {

    }

}