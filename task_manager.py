"""
Task Manager with File Persistence -- ISE102.

Adds the software-engineering concept this subject cares about: state that
survives between runs. Tasks are stored as objects, serialised to JSON on
every change, and reloaded on startup. Good vehicle for writing use cases and
acceptance criteria (e.g. "Given a saved task list, when the app restarts,
then the tasks reappear").

Run:  python3 task_manager.py
"""

from __future__ import annotations
import json
import os
from dataclasses import dataclass, asdict
from datetime import date
from enum import Enum


class Priority(str, Enum):
    LOW = "low"
    MEDIUM = "medium"
    HIGH = "high"


@dataclass
class Task:
    task_id: int
    title: str
    priority: str
    done: bool = False
    created: str = ""

    def __post_init__(self) -> None:
        if not self.created:
            self.created = date.today().isoformat()


class TaskManager:
    """CRUD over tasks with automatic JSON persistence."""

    def __init__(self, data_file: str = "tasks.json") -> None:
        self.data_file = data_file
        self.tasks: list[Task] = []
        self._next_id = 1
        self.load()

    def add(self, title: str, priority: Priority) -> Task:
        if not title.strip():
            raise ValueError("Task title cannot be empty.")
        task = Task(self._next_id, title.strip(), priority.value)
        self.tasks.append(task)
        self._next_id += 1
        self.save()
        return task

    def complete(self, task_id: int) -> None:
        self._require(task_id).done = True
        self.save()

    def delete(self, task_id: int) -> None:
        task = self._require(task_id)
        self.tasks.remove(task)
        self.save()

    def _require(self, task_id: int) -> Task:
        for task in self.tasks:
            if task.task_id == task_id:
                return task
        raise KeyError(f"No task with id {task_id}.")

    # ---- persistence ------------------------------------------------------- #
    def save(self) -> None:
        payload = {"next_id": self._next_id, "tasks": [asdict(t) for t in self.tasks]}
        with open(self.data_file, "w", encoding="utf-8") as fh:
            json.dump(payload, fh, indent=2)

    def load(self) -> None:
        if not os.path.exists(self.data_file):
            return
        with open(self.data_file, encoding="utf-8") as fh:
            payload = json.load(fh)
        self._next_id = payload.get("next_id", 1)
        self.tasks = [Task(**t) for t in payload.get("tasks", [])]


_PRIORITY_ORDER = {"high": 0, "medium": 1, "low": 2}


def _list_tasks(manager: TaskManager) -> None:
    if not manager.tasks:
        print("  (no tasks -- add one!)")
        return
    ordered = sorted(manager.tasks, key=lambda t: (t.done, _PRIORITY_ORDER[t.priority]))
    for t in ordered:
        box = "[x]" if t.done else "[ ]"
        print(f"  {box} #{t.task_id} ({t.priority:6}) {t.title}   (added {t.created})")


def _choose_priority() -> Priority:
    mapping = {"1": Priority.HIGH, "2": Priority.MEDIUM, "3": Priority.LOW}
    while True:
        choice = input("Priority -- 1) high 2) medium 3) low: ").strip()
        if choice in mapping:
            return mapping[choice]
        print("  Choose 1, 2 or 3.")


def _prompt_int(message: str) -> int:
    while True:
        try:
            return int(input(message).strip())
        except ValueError:
            print("  Enter a whole number.")


def main() -> None:
    manager = TaskManager()
    print("=== Task Manager ===  (tasks are saved automatically)")
    while True:
        print("\n  1. Add task\n  2. List tasks\n  3. Complete task\n  4. Delete task\n  0. Quit")
        choice = input("Choose: ").strip()
        try:
            if choice == "1":
                title = input("Task title: ")
                manager.add(title, _choose_priority())
                print("  Added and saved.")
            elif choice == "2":
                _list_tasks(manager)
            elif choice == "3":
                manager.complete(_prompt_int("Task id to complete: "))
                print("  Marked done.")
            elif choice == "4":
                manager.delete(_prompt_int("Task id to delete: "))
                print("  Deleted.")
            elif choice == "0":
                print("Goodbye. Your tasks are saved.")
                return
            else:
                print("  Unknown option.")
        except (ValueError, KeyError) as err:
            print(f"  Error: {err}")


if __name__ == "__main__":
    main()
