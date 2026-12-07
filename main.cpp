#include <iostream>
#include <string>
#include <stack>
#include <sstream>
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

// ADD JOB FUNCTION -------------------------------------------------------------------------------------------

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

// FIND JOB FUNCTION -------------------------------------------------------------------------------------------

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

// ENQUEUE FUNCTION -------------------------------------------------------------------------------------------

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

// DEQUEUE FUNCTION -------------------------------------------------------------------------------------------

int dequeue(EditingQueue& queue)
{
    if(queue.count == 0)
    {
        return 0;
    }

    int job_ID = queue.job_ids[queue.front];
    queue.front = (queue.front + 1) % 10;
    queue.count--;
    return job_ID;
}

// COMPLETE NEXT FUNCTION -------------------------------------------------------------------------------------------

bool completeNext(EditingQueue& queue, Job job_array[], stack<int>& completed_ids)
{
    if(queue.count == 0)
    {
        return false;
    }

    int job_ID = queue.job_ids[queue.front];
    Job* job = findJob(job_array, job_ID);
    
    if(job == nullptr)
    {
        return false;
    }

    dequeue(queue);
    job->status = "Complete";
    completed_ids.push(job_ID);
    return true;
}

// UNDO COMPLETE FUNCTION -------------------------------------------------------------------------------------------

bool undoComplete(EditingQueue& queue, Job job_array[], stack<int>& completed_ids)
{
    if(completed_ids.empty() || queue.count == 10)
    {
        return false;
    }

    int job_ID = completed_ids.top();
    Job* job = findJob(job_array, job_ID);
    if(job == nullptr)
    {
        return false;
    }

    queue.front = (queue.front + 9) % 10;
    queue.job_ids[queue.front] = job_ID;
    queue.count++;

    job->status = "Pending";
    completed_ids.pop();
    return true;
}

// PRINT CURRENT -------------------------------------------------------------------------------------------

void printQueue(EditingQueue& queue, Job job_array[])
{

}

// PRINT COMPLETED -------------------------------------------------------------------------------------------

void printCompleted(stack<int> completed_ids, Job job_array[])
{

}

// PRINT ALL -------------------------------------------------------------------------------------------

void printAllJobs(Job job_array[])
{

}

// -------------------------------------------------------------------------------------------

int main()
{
    EditingQueue queue;
    Job job_array[10]{};
    stack<int> completed_ids;

    string choice;
    while (true)
    {
        cout << "\n1. View next shoot\n2. Complete next\n3. Undo completion\n4. Find shoot by ID\n5. Add shoot\n0. Quit\nChoice: ";
        if(!getline(cin, choice) || choice == "0")
        {
            break;
        }

        if(choice == "2")
        {
            if(completeNext(queue, job_array, completed_ids))
            {
                cout << "Shoot marked complete." << endl;
            }
            else
            {
                cout << "No shoot could be completed." << endl;
            }
            continue;
        }

        if(choice == "3")
        {
            if(undoComplete(queue, job_array, completed_ids))
            {
                cout << "Shoot restored to the front of the queue." << endl;
            }
            else
            {
                cout << "No completion could be undone." << endl;
            }
            continue;
        }

        if(choice == "4" || choice == "5")
        {
            cout << "Job ID: ";
            string input;
            if(!getline(cin, input))
            {
                break;
            }

            istringstream id_input(input);
            int job_id;
            char extra;
            if(!(id_input >> job_id) || job_id <= 0 || (id_input >> extra))
            {
                cout << "Enter a positive whole-number ID." << endl;
                continue;
            }

            if(choice == "4")
            {
                Job* found = findJob(job_array, job_id);
                if(found == nullptr)
                {
                    cout << "No shoot found with that ID." << endl;
                }
                else
                {
                    cout << found->shoot_name << " (ID: " << job_id << ") - " << found->status << endl;
                }
                continue;
            }

            if(queue.count == 10)
            {
                cout << "The editing queue is full." << endl;
                continue;
            }

            cout << "Shoot name: ";
            string shoot_name;
            if(!getline(cin, shoot_name))
            {
                break;
            }
            if(shoot_name.find_first_not_of(" \t") == string::npos)
            {
                cout << "Enter a shoot name: " << endl;
                continue;
            }

            if(addJob(job_array, job_id, shoot_name, "Pending") != nullptr)
            {
                enqueue(queue, job_id);
                cout << "Shoot added." << endl;
            }
            else
            {
                cout << "That ID is already in use or the job table is full." << endl;
            }
            continue;
        }

        if(choice != "1")
        {
            cout << "Invalid choice. Try again.";
            continue;
        }

        if(queue.count == 0)
        {
            cout << "No shoots waiting." << endl;
            continue;
        }

        int next_id = queue.job_ids[queue.front];
        Job* next = findJob(job_array, next_id);
        if(next != nullptr)
        {
            cout << "Next shoot: " << next->shoot_name << " (ID: " << next_id << ")\n";
        }
    }

}