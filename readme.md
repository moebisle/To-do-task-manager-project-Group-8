# Project Description: Personal To-Do & Task Manager (Group 8 — BCS11)
---

```
taskmanager_project/
├── README.md
├── milestone-1/  ← Algorithm design 
    ├── CS11_Group8_Project_Charter.pdf
    └── M1_Algorithm_Design.pdf
├── milestone-2/          ← C implementation
    ├── CS11_Group8_Task_Manager_Short_Report.docx
    └── taskmanager.c
├── milestone-3/          ← Python + SQLite
    ├── Milestone3_Report.docx
    ├── project.db
    ├── project.py
    └── setup_db.py
├── milestone-4/          ← Flask / Django web app
├── milestone-5/          ← Security & governance
└── milestone-6/          ← Final documentation
```

## Overview
Our **Personal To-Do & Task Manager** is a group project built by six Computer Science students (**Class of BCS11, Group 8**). It helps users create, view, update, and delete daily tasks, with data safely stored in a SQLite database (`project.db`).

The project is split into **six milestones**, with each team member owning one main part—from planning and coding to web integration, security, and documentation.

---

## Six Milestones & Team Roles

| Milestone | Role | Team Member | ID |
| :--- | :--- | :--- | :--- |
| **M1** | Project Lead & Planning | Mohammed Abdirisak Hassan | 5007 |
| **M2** | C Programming | Ruweydo Daahir Ali | 6734 |
| **M3** | Python & SQLite Database | Sabrin Aadam Mohammed | 6444 |
| **M4** | Web App (Flask / Django) | Mustafa Farhan Mahamoud | 6470 |
| **M5** | Security & Input Safety | Ahmednur Abdullahi Mohammed | 6535 |
| **M6** | Documentation & Final Report | Abdirihman Hassan Abshir | 6519 |

---


# Developed by Group 9 (BCS11), the **Personal To-Do & Task Manager** 
is a simple, reliable task-tracking application built across six milestones. It uses Python and SQLite (`project.db`) to manage tasks, supported by C utilities, Flask/Django web integration, basic security checks, and clear project documentation.


# Project 
# Personal To-Do List task manager

Real-world problem:

- A student may have many personal university tasks and can forget, lose track of, or struggle to organize them. 
The system helps the student create, view, update, complete, and delete their own tasks.

## computational thinking decomposition
```                    
                  REAL-WORLD PROBLEM
                           │
                           ▼
                 Student has many tasks
                           │
                           ▼
                    DECOMPOSITION
                           │
        ┌──────────────────┼──────────────────┐
        ▼                  ▼                  ▼
   Create Task         View Tasks        Manage Task
                                             │
                                  ┌──────────┼──────────┐
                                  ▼          ▼          ▼
                               Update    Complete    Delete

```


##  Graph / Flow Diagram
---


                         START
                           │
                           ▼
                Display Task Menu
                           │
                           ▼
                  Choose Operation
                           │
          ┌────────────────┼────────────────┐
          ▼                ▼                ▼
     Create Task       View Tasks       Manage Task
          │                │                │
          ▼                ▼          ┌─────┼─────┐
   Enter task data     Display all    ▼     ▼     ▼
          │             tasks       Update Complete Delete
          ▼                │          │      │      │
      Save Task            │          ▼      ▼      ▼
          │                │       Save   Save   Remove
          └────────────────┴─────────┴──────┴──────┘
                           │
                           ▼
                          END

```


## Task Information
---
```
Task
├── Title
├── Description
├── Date
├── Priority
└── Status
```

## Algorithm pseudocode
----
```
START

    Display task management options
    Choose an operation

    IF operation = Create Task
        Enter task information
        Save task

    ELSE IF operation = View Tasks
        Display student's tasks

    ELSE IF operation = Update Task
        Select task
        Change task information
        Save changes

    ELSE IF operation = Complete Task
        Select task
        Change status to Completed
        Save changes

    ELSE IF operation = Delete Task
        Select task
        Remove task

    END IF

END

```
---
## Big-O Notation

**n = number of tasks **.

| Operation     | Algorithm                           | Time Complexity |
|---------------|-------------------------------------|-----------------|
| Create Task   | Add a new task                      | **O(1)**        |
| View Tasks    | Go through/display tasks            | **O(n)**        |
| Update Task   | Search for task, then update        | **O(n)**        |
| Complete Task | Search for task, then change status | **O(n)**        |
| Delete Task   | Search for task, then remove        | **O(n)**        |

reason Update, Complete, and Delete are O(n) in your current design is that if you're using a basic list/array, **the computer may need to check tasks one by one to find the selected task**.

### example 
### Linear search : system checks tasks one by one until it finds the selected task.
### search complexity : O(n)
```
Task 1 → Task 2 → Task 3 → ... → Task n
                       ↑
                  find target

```
