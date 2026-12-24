# setup_db.py -- run this ONCE to create project.db
# Milestone 3, Group 8 - Personal To-Do List Task Manager

import sqlite3

conn = sqlite3.connect("project.db")
cur = conn.cursor()

cur.execute("DROP TABLE IF EXISTS tasks")
cur.execute("""
CREATE TABLE tasks (
    id INTEGER PRIMARY KEY,
    title TEXT,
    description TEXT,
    due_date TEXT,
    priority TEXT,
    status TEXT
)
""")

cur.execute("INSERT INTO tasks VALUES (1, 'Finish CS Milestone 3', 'Python code, SQLite database, and report', '2026-12-20', 'High', 'Pending')")
cur.execute("INSERT INTO tasks VALUES (2, 'Study data structures', 'Arrays, linked lists, stacks, and queues', '2026-12-18', 'High', 'Pending')")
cur.execute("INSERT INTO tasks VALUES (3, 'Debug C program lab', 'Fix segmentation fault in lab exercise 4', '2026-12-16', 'Medium', 'Pending')")
cur.execute("INSERT INTO tasks VALUES (4, 'Submit IT networking assignment', 'OSI model and IP addressing worksheet', '2026-12-15', 'Medium', 'Completed')")
cur.execute("INSERT INTO tasks VALUES (5, 'Practice SQL queries', 'SELECT, INSERT, UPDATE, DELETE exercises', '2026-12-19', 'Low', 'Pending')")

conn.commit()
conn.close()
print("Database project.db created with 5 tasks.")
