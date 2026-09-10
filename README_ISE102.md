# ISE102 — Introduction to Software Engineering (Python)

Five programs demonstrating the software-engineering *process*: requirements,
procedural-to-OOP design, validation, and persistence.

| File | What it demonstrates |
|------|----------------------|
| `library_management.py` | **Flagship software project.** OOP domain model (Book/Member/Loan/Library), full CRUD, JSON persistence, UML-mappable classes. |
| `rpg_procedural.py` | Procedural style: functions over shared dictionaries (the "before"). |
| `rpg_oop.py` | Same game refactored to classes with inheritance + polymorphism (the "after"). Compare the two for your report. |
| `atm_simulation.py` | Verification & validation: PIN auth, guarded deposit/withdraw, transaction log. Demo PIN is `1234`. |
| `task_manager.py` | Use cases + acceptance criteria with automatic save/load to `tasks.json`. |

## Running

```bash
python3 library_management.py
python3 rpg_procedural.py
python3 rpg_oop.py
python3 atm_simulation.py
python3 task_manager.py
```

Requires Python 3.10+ (uses `X | Y` type hints and `match`-free dataclasses).
`library_management.py` and `task_manager.py` create small JSON data files on
first run; delete them to reset state.
