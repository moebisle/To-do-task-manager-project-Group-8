// Personal To-Do List Task Manager
//  Complete C Source Code  |  BCS11 Group 8



#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TITLE_LENGTH 100
#define DESCRIPTION_LENGTH 256
#define DATE_LENGTH 11

typedef enum {
    PRIORITY_HIGH = 1,
    PRIORITY_MEDIUM,
    PRIORITY_LOW
} Priority;

typedef enum {
    STATUS_PENDING = 1,
    STATUS_COMPLETED
} TaskStatus;

typedef struct {
    int id;
    char title[TITLE_LENGTH];
    char description[DESCRIPTION_LENGTH];
    char due_date[DATE_LENGTH];
    Priority priority;
    TaskStatus status;
} Task;

static bool read_line(const char *prompt, char *buffer, size_t size)
{
    for (;;) {
        size_t length;
        int character;

        fputs(prompt, stdout);
        fflush(stdout);

        if (fgets(buffer, (int)size, stdin) == NULL) {
            return false;
        }

        length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[--length] = '\0';
        } else {
            character = getchar();
            if (character != '\n' && character != EOF) {
                while (character != '\n' && character != EOF) {
                    character = getchar();
                }
                printf("Input is too long. Use at most %zu characters.\n", size - 1);
                continue;
            }
        }

        if (length > 0 && buffer[length - 1] == '\r') {
            buffer[--length] = '\0';
        }
        return true;
    }
}

static void trim_whitespace(char *text)
{
    char *start = text;
    size_t length;

    while (isspace((unsigned char)*start)) {
        start++;
    }

    length = strlen(start);
    while (length > 0 && isspace((unsigned char)start[length - 1])) {
        length--;
    }

    memmove(text, start, length);
    text[length] = '\0';
}

static bool read_required_text(const char *prompt, char *buffer, size_t size)
{
    for (;;) {
        if (!read_line(prompt, buffer, size)) {
            return false;
        }
        trim_whitespace(buffer);
        if (buffer[0] != '\0') {
            return true;
        }
        puts("This field cannot be empty.");
    }
}

static bool read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char line[64];

    for (;;) {
        char *end;
        long parsed;

        if (!read_line(prompt, line, sizeof(line))) {
            return false;
        }

        errno = 0;
        parsed = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (line[0] == '\0' || end == line || *end != '\0' || errno == ERANGE ||
            parsed < minimum || parsed > maximum) {
            printf("Enter a whole number from %d to %d.\n", minimum, maximum);
            continue;
        }

        *value = (int)parsed;
        return true;
    }
}

static bool is_leap_year(int year)
{
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

static bool is_valid_date(const char *date)
{
    static const int days_in_month[] = {31, 28, 31, 30, 31, 30,
                                        31, 31, 30, 31, 30, 31};
    int year;
    int month;
    int day;
    int maximum_day;
    size_t i;

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) {
            return false;
        }
    }

    year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 +
           (date[2] - '0') * 10 + (date[3] - '0');
    month = (date[5] - '0') * 10 + (date[6] - '0');
    day = (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    maximum_day = days_in_month[month - 1];
    if (month == 2 && is_leap_year(year)) {
        maximum_day = 29;
    }
    return day >= 1 && day <= maximum_day;
}

static bool read_due_date(char date[DATE_LENGTH])
{
    for (;;) {
        if (!read_line("Due date (YYYY-MM-DD): ", date, DATE_LENGTH)) {
            return false;
        }
        if (is_valid_date(date)) {
            return true;
        }
        puts("Enter a valid calendar date in YYYY-MM-DD format.");
    }
}

static bool read_task_details(Task *task)
{
    int priority_choice;

    if (!read_required_text("Title: ", task->title, sizeof(task->title))) {
        return false;
    }
    if (!read_line("Description (may be blank): ", task->description,
                   sizeof(task->description))) {
        return false;
    }
    if (!read_due_date(task->due_date)) {
        return false;
    }

    puts("Priority: 1) High  2) Medium  3) Low");
    if (!read_integer("Choose priority: ", 1, 3, &priority_choice)) {
        return false;
    }
    task->priority = (Priority)priority_choice;
    return true;
}

static const char *priority_name(Priority priority)
{
    switch (priority) {
        case PRIORITY_HIGH:
            return "High";
        case PRIORITY_MEDIUM:
            return "Medium";
        case PRIORITY_LOW:
            return "Low";
        default:
            return "Unknown";
    }
}

static const char *status_name(TaskStatus status)
{
    return status == STATUS_COMPLETED ? "Completed" : "Pending";
}

static void display_menu(void)
{
    puts("\n=== Personal To-Do List Task Manager ===");
    puts("1. Create task");
    puts("2. View tasks");
    puts("3. Update task");
    puts("4. Complete task");
    puts("5. Delete task");
    puts("0. Exit");
}

static void display_task(const Task *task)
{
    printf("\nID: %d\nTitle: %s\nDescription: %s\nDue date: %s\n"
           "Priority: %s\nStatus: %s\n",
           task->id, task->title,
           task->description[0] == '\0' ? "(none)" : task->description,
           task->due_date, priority_name(task->priority),
           status_name(task->status));
}

static void view_tasks(const Task tasks[], int task_count)
{
    int i;

    if (task_count == 0) {
        puts("There are no tasks to display.");
        return;
    }

    printf("\n--- %d task(s) ---\n", task_count);
    for (i = 0; i < task_count; i++) {
        display_task(&tasks[i]);
    }
}

static int find_task_index(const Task tasks[], int task_count, int id)
{
    int i;

    for (i = 0; i < task_count; i++) {
        if (tasks[i].id == id) {
            return i;
        }
    }
    return -1;
}

static bool select_task(const Task tasks[], int task_count, int *index)
{
    int id;

    if (task_count == 0) {
        puts("There are no tasks to manage.");
        *index = -1;
        return true;
    }

    view_tasks(tasks, task_count);
    if (!read_integer("Enter the task ID: ", 1, INT_MAX, &id)) {
        return false;
    }

    *index = find_task_index(tasks, task_count, id);
    if (*index == -1) {
        puts("No task has that ID.");
    }
    return true;
}

static bool create_task(Task tasks[], int *task_count, int *next_id)
{
    Task task = {0};

    if (*task_count >= MAX_TASKS) {
        printf("The task list is full (maximum %d tasks).\n", MAX_TASKS);
        return true;
    }

    puts("\nEnter the new task details.");
    if (!read_task_details(&task)) {
        return false;
    }

    task.id = *next_id;
    task.status = STATUS_PENDING;
    tasks[*task_count] = task;
    (*task_count)++;
    (*next_id)++;

    printf("Task %d was created.\n", task.id);
    return true;
}

static bool update_task(Task tasks[], int task_count)
{
    int index;
    Task updated;

    if (!select_task(tasks, task_count, &index)) {
        return false;
    }
    if (index == -1) {
        return true;
    }

    updated = tasks[index];
    puts("Enter the replacement details. The task status will be kept.");
    if (!read_task_details(&updated)) {
        return false;
    }

    tasks[index] = updated;
    puts("Task details were updated.");
    return true;
}

static bool complete_task(Task tasks[], int task_count)
{
    int index;

    if (!select_task(tasks, task_count, &index)) {
        return false;
    }
    if (index == -1) {
        return true;
    }

    if (tasks[index].status == STATUS_COMPLETED) {
        puts("This task is already completed.");
    } else {
        tasks[index].status = STATUS_COMPLETED;
        puts("Task marked as completed.");
    }
    return true;
}

static bool delete_task(Task tasks[], int *task_count)
{
    int index;
    int i;

    if (!select_task(tasks, *task_count, &index)) {
        return false;
    }
    if (index == -1) {
        return true;
    }

    for (i = index; i < *task_count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    (*task_count)--;
    puts("Task deleted.");
    return true;
}

int main(void)
{
    Task tasks[MAX_TASKS] = {0};
    int task_count = 0;
    int next_id = 1;
    int choice;
    bool keep_running = true;

    while (keep_running) {
        display_menu();
        if (!read_integer("Choose an option: ", 0, 5, &choice)) {
            putchar('\n');
            break;
        }

        switch (choice) {
            case 1:
                keep_running = create_task(tasks, &task_count, &next_id);
                break;
            case 2:
                view_tasks(tasks, task_count);
                break;
            case 3:
                keep_running = update_task(tasks, task_count);
                break;
            case 4:
                keep_running = complete_task(tasks, task_count);
                break;
            case 5:
                keep_running = delete_task(tasks, &task_count);
                break;
            case 0:
                keep_running = false;
                break;
            default:
                break;
        }
    }

    puts("Task manager closed.");
    return EXIT_SUCCESS;
}
