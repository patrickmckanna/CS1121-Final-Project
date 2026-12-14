#include <iomanip>
#include <iostream>
#include <string>
#include <stack>
#include <sstream>
using namespace std;

enum class JobStatus { Inquiry, Booked, PostProduction, Complete };

struct Job // The hash table stroes one record per shoot, including any completed shoots.
{
    int job_ID;
    string shoot_name;
    JobStatus status;
    string description;
    string scheduled_at; // YYYYY-MM-DD HH:MM
};

// This is a circular queue that stores IDs of shoots that are ready to be edited. Front is the next slot to read.
struct EditingQueue
{
    int job_ids[10]{};
    int front = 0;
    int count = 0;
};

const char* statusLabel(JobStatus status)
{
    switch (status)
    {
        case JobStatus::Inquiry: return "Inquiry";
        case JobStatus::Booked: return "Booked";
        case JobStatus::PostProduction: return "Post-Production";
        case JobStatus::Complete: return "Complete";
    }
    return "Unknown";
}

// ADD JOB FUNCTION -------------------------------------------------------------------------------------------

Job* addJob(Job job_array[], int job_ID, string shoot_name, JobStatus status, string description, string scheduled_at)
{

    if(job_ID <= 0)
    {
        return nullptr;
    }

    int index = job_ID % 10;

    //If the next slot is occupied by a something, check the next slot and wrap at the end of the table.
    for(int checked = 0; checked < 10; checked++)
    {
        if(job_array[index].job_ID == job_ID)
        {
            return nullptr;
        }
        
        if(job_array[index].job_ID == 0)
        {
            job_array[index] = {job_ID, shoot_name, status, description, scheduled_at};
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
        
        // ID of 0 = an unused slot. A seach can stop here because job records are not deleted.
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
    job->status = JobStatus::Complete;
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
        return false; // Move back one slot to restore the shoot before the current front. Slot 0 wraps back to 9.
    }

    queue.front = (queue.front + 9) % 10;
    queue.job_ids[queue.front] = job_ID;
    queue.count++;

    job->status = JobStatus::PostProduction;
    completed_ids.pop();
    return true;
}

// PRINT ALL -------------------------------------------------------------------------------------------

void printAllJobs(Job job_array[])
{
    constexpr int id_width = 3;
    constexpr int status_width = 16;
    const auto original_flags = cout.flags();
    bool found_any = false;

    for(int i = 0; i < 10; i++)
    {
        const Job& job = job_array[i];
        if(job.job_ID == 0)
        {
            continue;
        }

        if(!found_any)
        {
            cout << '\n' << left << setw(id_width) << "ID"
                 << " | " << setw(status_width) << "Status" << " | Shoot\n";
            cout << string(id_width + 1, '-') << '+'
                 << string(status_width + 2, '-') << "+--------------------\n";
            found_any = true;
        }

        cout << setw(id_width) << job.job_ID
             << " | " << setw(status_width) << statusLabel(job.status)
             << " | " << job.shoot_name << '\n';
    }

    cout.flags(original_flags);

    if(!found_any)
    {
        cout << "No shoots yet. Use option 5 to add one." << endl;
    }
}

// -------------------------------------------------------------------------------------------

int main()
{
    EditingQueue queue;
    Job job_array[10]{};
    stack<int> completed_ids;

    int next_job_id = 1;
    string choice;
    while (true)
    {
        // Print menu with all options
        cout << "\n=== Photography Editing Queue ===" << endl << endl;
        cout << "Editing Queue (" << queue.count << " ready)\n1. View next edit\n2. Complete next\n3. Undo completion\n" << endl;
        cout << "Manage Shoots\n4. Find shoot by ID\n5. Add shoot\n6. Advance shoot status\n7. List all shoots\n\n0. Quit\n\nChoice: ";
        
        // Check if there is no input or 0 is the input. If so, end program.
        if(!getline(cin, choice) || choice == "0")
        {
            break;
        }

        // Get the job at the front of the queue, mark is as completed and print its info. If no shoots are in the queue, print that its so.
        if(choice == "2")
        {
            if(completeNext(queue, job_array, completed_ids))
            {
                int completed_id = completed_ids.top();
                Job* completed = findJob(job_array, completed_id);

                cout << "Completed: " << completed->shoot_name << " (ID: " << completed_id << ")" << endl;
            }
            else
            {
                cout << "No shoots are ready to edit." << endl;
            }
            continue;
        }

        // Get the most recent completed ID, make a new job with the info from the last completed job in a stack, resotre it, and print its info.
        // If you cannot do that, print that its so.
        if(choice == "3")
        {
            if(undoComplete(queue, job_array, completed_ids))
            {
                int restored_id = queue.job_ids[queue.front];
                Job* restored = findJob(job_array, restored_id);

                cout << "Restored to the front: " << restored->shoot_name << " (ID: " << restored_id << ")" << endl;
            }
            else
            {
                cout << "No completion could be undone." << endl;
            }
            continue;
        }

        // 4: Get an ID from the user. Only accept positive integers. If user doesn't input positive ints, reject input.
        // Use findJob to find the job from the given ID. If a job is not found, state that.
        // If a job is found, list its name, ID, description, and date/time. If no date/time, state unscheguled.
        // 6: 
        if(choice == "4" || choice == "6")
        {
            cout << "Job ID: ";
            string input;
            if(!getline(cin, input))
            {
                break;
            }

            // Accept one positive int. Reject extra characters.
            istringstream id_input(input);
            int job_id;
            char extra;
            if(!(id_input >> job_id) || job_id <= 0 || (id_input >> extra))
            {
                cout << "Enter a positive whole-number ID." << endl;
                continue;
            }
            
            Job* found = findJob(job_array, job_id);
            if(found == nullptr)
            {
                cout << "No shoot found with that ID." << endl;
                continue;
            }

            if(choice == "4")
            {
                cout << found->shoot_name << " (ID: " << job_id << ") - " << statusLabel(found->status) << endl;
                cout << "Description: " << found->description << endl;
                cout << "Shoot date and time: ";
                if(found->scheduled_at.empty())
                {
                    cout << "Unscheduled" << endl;
                }
                else
                {
                    cout << found->scheduled_at << endl;
                }
                continue;
            }

            switch (found->status)
            {
                // A booked shoot enters the editing queue once it moves to post-prod.
                case JobStatus::Inquiry:
                    found->status = JobStatus::Booked;
                    cout << "Shoot booked." << endl;
                    break;

                case JobStatus::Booked:
                    if(enqueue(queue, job_id))
                    {
                        found->status = JobStatus::PostProduction;
                        cout << "Shoot added to the editing queue." << endl;
                    }
                    else
                    {
                        cout << "The editing queue is full." << endl;
                    }
                    break;

                case JobStatus::PostProduction:
                    cout << "Use Complete next to finish the shoot at the front." << endl;
                    break;

                case JobStatus::Complete:
                    cout << "This shoot is already complete." << endl;
                    break;
            }
            continue;
        }

        if(choice == "5")
        {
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

            string description;
            cout << "Description: ";
            if(!getline(cin, description))
            {
                break;
            }

            string scheduled_at;
            cout << "Scheduled date and time (YYYY-MM-DD HH:MM, or blank): ";
            if(!getline(cin, scheduled_at))
            {
                break;
            }

            if(addJob(job_array, next_job_id, shoot_name, JobStatus::Inquiry, description, scheduled_at) != nullptr)
            {
                cout << "Shoot added (ID: " << next_job_id << ")" << endl;
                next_job_id++;
            }
            else
            {
                cout << "The job table is full." << endl;
            }
            continue;
        }

        if(choice == "7")
        {
            printAllJobs(job_array);
            continue;
        }
        
        if(choice != "1")
        {
            cout << "Invalid choice. Try again." << endl;
            continue;
        }

        if(queue.count == 0)
        {
            cout << "No shoots are ready to edit. Use option 6 to advance a shoot." << endl;
            continue;
        }

        int next_id = queue.job_ids[queue.front];
        Job* next = findJob(job_array, next_id);
        
        if(next != nullptr)
        {
            cout << "Next shoot: " << next->shoot_name << " (ID: " << next_id << ")" << endl;
        }
    }
}
