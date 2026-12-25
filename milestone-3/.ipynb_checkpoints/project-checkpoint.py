

import sqlite3
from pathlib import Path

DB_PATH = Path(__file__).resolve().parent / "project.db"


def get_connection(db_path: Path = DB_PATH) -> sqlite3.Connection:
    conn = sqlite3.connect(db_path)
    conn.row_factory = sqlite3.Row
    return conn


def init_db(conn: sqlite3.Connection) -> None:
    conn.execute(
        """
        CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            description TEXT DEFAULT '',
            priority TEXT NOT NULL DEFAULT 'Medium',
            status TEXT NOT NULL DEFAULT 'Pending',
            due_date TEXT DEFAULT ''
        )
        """
    )
    conn.commit()


def fetch_all_tasks(conn: sqlite3.Connection) -> list[sqlite3.Row]:
    cursor = conn.execute(
        "SELECT id, title, description, priority, status, due_date FROM tasks ORDER BY id ASC"
    )
    return cursor.fetchall()


def get_last_task_id(conn: sqlite3.Connection) -> int | None:
    row = conn.execute("SELECT id FROM tasks ORDER BY id DESC LIMIT 1").fetchone()
    return int(row["id"]) if row is not None else None


def view_all_tasks(conn: sqlite3.Connection) -> None:
    tasks = fetch_all_tasks(conn)
    print(f"\n--- {len(tasks)} task(s) ---")
    for task in tasks:
        print(
            f"[{task['id']}] {task['title']} "
            f"({task['priority']}, {task['status']}) due {task['due_date']}"
        )


def find_task_by_id(conn: sqlite3.Connection, task_id: int) -> sqlite3.Row | None:
    cursor = conn.execute(
        "SELECT id, title, description, priority, status, due_date FROM tasks WHERE id = ?",
        (task_id,),
    )
    task = cursor.fetchone()
    if task is None:
        print(f"Not found: task ID {task_id}")
        return None

    print(f"Found: [{task['id']}] {task['title']}")
    print(f"  Description: {task['description']}")
    print(f"  Due: {task['due_date']} | Priority: {task['priority']} | Status: {task['status']}")
    return task


def add_task(conn: sqlite3.Connection) -> None:
    title = input("Title: ").strip()
    if not title:
        print("Title cannot be empty.")
        return
    description = input("Description: ").strip()
    priority = input("Priority (Low/Medium/High) [Medium]: ").strip() or "Medium"
    due_date = input("Due date (YYYY-MM-DD): ").strip()

    conn.execute(
        """
        INSERT INTO tasks (title, description, priority, status, due_date)
        VALUES (?, ?, ?, 'Pending', ?)
        """,
        (title, description, priority, due_date),
    )
    conn.commit()
    print("Task added.")


def update_task_status(conn: sqlite3.Connection) -> None:
    raw_id = input("Task ID to update: ").strip()
    if not raw_id.isdigit():
        print("Invalid ID.")
        return
    task_id = int(raw_id)
    status = input("New status (Pending/Completed): ").strip()
    if status not in {"Pending", "Completed"}:
        print("Status must be Pending or Completed.")
        return

    cur = conn.execute("UPDATE tasks SET status = ? WHERE id = ?", (status, task_id))
    conn.commit()
    if cur.rowcount == 0:
        print(f"Not found: task ID {task_id}")
    else:
        print("Status updated.")


def delete_task(conn: sqlite3.Connection) -> None:
    raw_id = input("Task ID to delete: ").strip()
    if not raw_id.isdigit():
        print("Invalid ID.")
        return
    task_id = int(raw_id)

    cur = conn.execute("DELETE FROM tasks WHERE id = ?", (task_id,))
    conn.commit()
    if cur.rowcount == 0:
        print(f"Not found: task ID {task_id}")
    else:
        print("Task deleted.")


def print_summary_counts(conn: sqlite3.Connection) -> None:
    pending = conn.execute(
        "SELECT COUNT(*) FROM tasks WHERE LOWER(status) = 'pending'"
    ).fetchone()[0]
    completed = conn.execute(
        "SELECT COUNT(*) FROM tasks WHERE LOWER(status) = 'completed'"
    ).fetchone()[0]
    print(f"\nSummary: {pending} pending, {completed} completed.")


def _extract_task_id(task) -> int:
    if isinstance(task, sqlite3.Row) or isinstance(task, dict):
        return int(task["id"])
    return int(task[0])


def run_milestone_tests(conn: sqlite3.Connection) -> None:
    tasks = fetch_all_tasks(conn)
    print(f"Loaded {len(tasks)} tasks from {DB_PATH.name}.")

    print("\n=== Test 1: View all tasks (normal) ===")
    view_all_tasks(conn)

    last_id = get_last_task_id(conn)
    if last_id is not None:
        print(f"\n=== Test 2: Find last task, ID {last_id} (edge) ===")
        find_task_by_id(conn, last_id)
    else:
        print("\n=== Test 2: Find last task (edge) ===")
        print("No tasks in database.")

    print("\n=== Test 3: Find ID 99 (not found) ===")
    find_task_by_id(conn, 99)

    print_summary_counts(conn)


def main() -> None:
    conn = get_connection()
    init_db(conn)

    try:
        while True:
            print("\n=== Personal To-Do Manager (Group 9) ===")
            print("1. View all tasks")
            print("2. Find task by ID")
            print("3. Add a task")
            print("4. Update task status")
            print("5. Delete a task")
            print("6. Summary counts")
            print("7. Run milestone tests")
            print("0. Exit")

            choice = input("Choose an option: ").strip()

            if choice == "1":
                view_all_tasks(conn)
            elif choice == "2":
                raw_id = input("Enter task ID: ").strip()
                if raw_id.isdigit():
                    find_task_by_id(conn, int(raw_id))
                else:
                    print("Invalid task ID.")
            elif choice == "3":
                add_task(conn)
            elif choice == "4":
                update_task_status(conn)
            elif choice == "5":
                delete_task(conn)
            elif choice == "6":
                print_summary_counts(conn)
            elif choice == "7":
                run_milestone_tests(conn)
            elif choice == "0":
                break
            else:
                print("Invalid option. Enter 0–7.")
    finally:
        conn.close()


if __name__ == "__main__":
    main()