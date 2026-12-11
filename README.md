# Photography Editing Queue
CS 1121 – Data Structures and Algorithms
University of Idaho | Fall 2026
Patrick McKanna | Cybersecurity Student
Developed as an individual final project for CS 1121 – Data Structures and Algorithms.
## Project Overview
The Photography Editing Queue is a C++ command-line application designed to help photographers manage photography shoots throughout their workflow, from initial inquiry to completion.

The project was inspired by my experience running McKanna Photography and managing multiple photography assignments at different stages of production.

The application demonstrates the practical implementation of several data structures and algorithms, including hash tables, circular queues, stacks, hashing, and linear probing.
## Features
- Create photography jobs with automatically assigned unique IDs.
- Store shoot names, descriptions, scheduled dates, and statuses.
- Search for individual shoots by their job IDs.
- Advance shoots through the photography workflow.
- Automatically add shoots to the editing queue when they enter post-production.
- Process editing jobs in first-in, first-out (FIFO) order.
- Undo completed editing jobs.
- Display all photography jobs and their current statuses.
- Validate menu selections and job ID inputs.
## Build and Run
### Requirements
- C++11 or newer
- A C++ compiler, such as GCC or Clang
- A terminal or command prompt
### Run
- **Linux/macOS:** ./editing_queue
- **Windows:** .\editing_queue.exe
## Walkthrough
### Main Menu
=== Photography Editing Queue ===

Editing Queue (0 ready)\
1\. View next edit\
2\. Complete next\
3\. Undo completion\
\
Manage Shoots\
4\. Find shoot by ID\
5\. Add shoot\
6\. Advance shoot status\
7\. List all shoots\
\
0\. Quit
### Workflow
Each photography job progresses through four statuses:

Inquiry -> Booked -> Post-Production -> Complete
AND
Complete --(Undo completeion)-> Post-Production

1. Select option 5 to create a new photography job. The job is assigned a unique ID and begins with the Inquiry status.
2. Select option 6 and enter the job ID to advance the shoot to Booked.
3. Once the shoot has taken place, advance its status again to Post-Production. This automatically adds the job to the editing queue.
4. Select option 1 to view the next shoot ready for editing.
6. Select option 2 to complete the shoot at the front of the editing queue.

If a shoot was completed prematurely, select option 3 to undo its completion and restore it to the front of the editing queue.
## Data Structures
### Hash Table
A fixed-size hash table stores photography job records, including completed jobs. Each record contains:

- Job ID
- Shoot name
- Job status
- Description
- Scheduled date and time

The hash table uses the job ID as its key. Linear probing is used to resolve collisions when multiple job IDs map to the same index.
### Circular Queue
An array-based circular queue stores the IDs of photography jobs that are ready for post-production.

The queue follows the first-in, first-out (FIFO) principle, ensuring that shoots are processed in the order in which they enter post-production.

The circular implementation allows the queue to wrap around the underlying array without shifting its elements.
### Stack
A stack implemented using the C++ Standard Library stores the IDs of completed photography jobs.

The stack follows the last-in, first-out (LIFO) principle, allowing the most recently completed shoot to be restored to the front of the editing queue.
### Algorithms and Complexity
#### Hashing and Linear Probing
The initial hash table index is calculated using: index = job_ID % 10;

If the calculated index is occupied, linear probing searches subsequent indices until the requested job or an available slot is found.
#### Circular Queue Operations
The next available queue index is calculated using: index = (queue.front + queue.count) % 10;

Modulo arithmetic allows the queue to wrap around the underlying array.
| Operation | Average Case | Worst Case |
| :--- | :--- | :--- |
| Add job | O(1) | O(n) |
| Find job | O(1) | O(n) |
| Enqueue | O(1) | O(1) |
| Dequeue | O(1) | O(1) |
| Complete next job | O(1) | O(n) |
| Undo completion | O(1) | O(n) |
| List all jobs | O(n) | O(n) |
## Current Limitations
- The hash table supports a maximum of 10 photography jobs.
- The editing queue supports a maximum of 10 job IDs.
- Job records cannot currently be deleted or modified after creation, except for their status.
- Job information is stored in memory and is lost when the application closes.
- Scheduled dates and times are stored as strings without date or time validation.
- The application currently uses a command-line interface.
## Future Improvements
- Persistent storage of photography jobs.
- Dynamically sized data structures.
- Editing and deletion of existing job records.
- Date and time validation.
- A graphical user interface.
- Priority-based editing and deadline management.
## License
Copyright 2026 Patrick McKanna. All rights reserved. Developed for educational purposes.