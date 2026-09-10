"""
Library Management System  --  ISE102 flagship "software project" deliverable.

Demonstrates the full mini-SDLC this subject assesses:
  * Requirements modelled as clear classes (Book, Member, Loan, Library).
  * Object-Oriented design with encapsulation and single responsibility.
  * CRUD operations (Create, Read, Update, Delete) over books and members.
  * Input validation and error handling.
  * File persistence (save/load) so state survives between runs.

UML mapping (for your report):
  Library  1 --- * Book
  Library  1 --- * Member
  Member   1 --- * Loan  * --- 1 Book

Run:  python3 library_management.py
"""

from __future__ import annotations
import json
import os
from dataclasses import dataclass, field, asdict
from datetime import date


# --------------------------------------------------------------------------- #
#  Domain entities
# --------------------------------------------------------------------------- #
@dataclass
class Book:
    """A single title in the catalogue."""
    book_id: int
    title: str
    author: str
    total_copies: int
    available_copies: int

    def is_available(self) -> bool:
        return self.available_copies > 0


@dataclass
class Loan:
    """Links one member to one borrowed book."""
    book_id: int
    date_borrowed: str  # ISO date string, kept simple for persistence


@dataclass
class Member:
    """A library patron who can borrow books."""
    member_id: int
    name: str
    loans: list[Loan] = field(default_factory=list)

    def has_borrowed(self, book_id: int) -> bool:
        return any(loan.book_id == book_id for loan in self.loans)


# --------------------------------------------------------------------------- #
#  Manager / service layer
# --------------------------------------------------------------------------- #
class Library:
    """Owns the collections and all the business rules."""

    def __init__(self, data_file: str = "library_data.json") -> None:
        self.data_file = data_file
        self.books: dict[int, Book] = {}
        self.members: dict[int, Member] = {}
        self._next_book_id = 1
        self._next_member_id = 1
        self.load()

    # ---- Book CRUD --------------------------------------------------------- #
    def add_book(self, title: str, author: str, copies: int) -> Book:
        if not title.strip() or not author.strip():
            raise ValueError("Title and author cannot be empty.")
        if copies < 1:
            raise ValueError("A book must have at least one copy.")
        book = Book(self._next_book_id, title.strip(), author.strip(), copies, copies)
        self.books[book.book_id] = book
        self._next_book_id += 1
        return book

    def update_book(self, book_id: int, title: str | None = None,
                    author: str | None = None) -> None:
        book = self._require_book(book_id)
        if title and title.strip():
            book.title = title.strip()
        if author and author.strip():
            book.author = author.strip()

    def delete_book(self, book_id: int) -> None:
        book = self._require_book(book_id)
        if book.available_copies != book.total_copies:
            raise ValueError("Cannot delete a book while copies are on loan.")
        del self.books[book_id]

    # ---- Member CRUD ------------------------------------------------------- #
    def add_member(self, name: str) -> Member:
        if not name.strip():
            raise ValueError("Member name cannot be empty.")
        member = Member(self._next_member_id, name.strip())
        self.members[member.member_id] = member
        self._next_member_id += 1
        return member

    def delete_member(self, member_id: int) -> None:
        member = self._require_member(member_id)
        if member.loans:
            raise ValueError("Cannot delete a member with outstanding loans.")
        del self.members[member_id]

    # ---- Borrowing rules --------------------------------------------------- #
    def borrow(self, member_id: int, book_id: int) -> None:
        member = self._require_member(member_id)
        book = self._require_book(book_id)
        if not book.is_available():
            raise ValueError(f"'{book.title}' has no available copies.")
        if member.has_borrowed(book_id):
            raise ValueError(f"{member.name} already has a copy of '{book.title}'.")
        book.available_copies -= 1
        member.loans.append(Loan(book_id, date.today().isoformat()))

    def return_book(self, member_id: int, book_id: int) -> None:
        member = self._require_member(member_id)
        book = self._require_book(book_id)
        loan = next((l for l in member.loans if l.book_id == book_id), None)
        if loan is None:
            raise ValueError(f"{member.name} has not borrowed '{book.title}'.")
        member.loans.remove(loan)
        book.available_copies += 1

    # ---- Lookups / guards -------------------------------------------------- #
    def _require_book(self, book_id: int) -> Book:
        if book_id not in self.books:
            raise KeyError(f"No book with id {book_id}.")
        return self.books[book_id]

    def _require_member(self, member_id: int) -> Member:
        if member_id not in self.members:
            raise KeyError(f"No member with id {member_id}.")
        return self.members[member_id]

    # ---- Persistence ------------------------------------------------------- #
    def save(self) -> None:
        payload = {
            "next_book_id": self._next_book_id,
            "next_member_id": self._next_member_id,
            "books": [asdict(b) for b in self.books.values()],
            "members": [asdict(m) for m in self.members.values()],
        }
        with open(self.data_file, "w", encoding="utf-8") as fh:
            json.dump(payload, fh, indent=2)

    def load(self) -> None:
        if not os.path.exists(self.data_file):
            return
        with open(self.data_file, encoding="utf-8") as fh:
            payload = json.load(fh)
        self._next_book_id = payload.get("next_book_id", 1)
        self._next_member_id = payload.get("next_member_id", 1)
        self.books = {b["book_id"]: Book(**b) for b in payload.get("books", [])}
        self.members = {}
        for m in payload.get("members", []):
            loans = [Loan(**l) for l in m.get("loans", [])]
            self.members[m["member_id"]] = Member(m["member_id"], m["name"], loans)


# --------------------------------------------------------------------------- #
#  Console interface
# --------------------------------------------------------------------------- #
def _prompt_int(message: str) -> int:
    while True:
        try:
            return int(input(message).strip())
        except ValueError:
            print("  Please enter a whole number.")


def main() -> None:
    lib = Library()
    actions = {
        "1": ("Add book", lambda: _ui_add_book(lib)),
        "2": ("List books", lambda: _ui_list_books(lib)),
        "3": ("Update book", lambda: _ui_update_book(lib)),
        "4": ("Delete book", lambda: _ui_delete_book(lib)),
        "5": ("Add member", lambda: _ui_add_member(lib)),
        "6": ("List members", lambda: _ui_list_members(lib)),
        "7": ("Borrow book", lambda: _ui_borrow(lib)),
        "8": ("Return book", lambda: _ui_return(lib)),
    }
    print("=== Library Management System ===")
    while True:
        print("\nMenu:")
        for key, (label, _) in actions.items():
            print(f"  {key}. {label}")
        print("  0. Save & quit")
        choice = input("Choose: ").strip()
        if choice == "0":
            lib.save()
            print("Saved. Goodbye.")
            return
        action = actions.get(choice)
        if action is None:
            print("Unknown option.")
            continue
        try:
            action[1]()
            lib.save()  # persist after every successful change
        except (ValueError, KeyError) as err:
            print(f"  Error: {err}")


def _ui_add_book(lib: Library) -> None:
    title = input("Title: ")
    author = input("Author: ")
    copies = _prompt_int("Copies: ")
    book = lib.add_book(title, author, copies)
    print(f"  Added #{book.book_id}: {book.title}")


def _ui_list_books(lib: Library) -> None:
    if not lib.books:
        print("  (no books)")
        return
    for b in lib.books.values():
        print(f"  #{b.book_id} {b.title} by {b.author} "
              f"[{b.available_copies}/{b.total_copies} available]")


def _ui_update_book(lib: Library) -> None:
    book_id = _prompt_int("Book id: ")
    title = input("New title (blank = keep): ")
    author = input("New author (blank = keep): ")
    lib.update_book(book_id, title, author)
    print("  Updated.")


def _ui_delete_book(lib: Library) -> None:
    lib.delete_book(_prompt_int("Book id: "))
    print("  Deleted.")


def _ui_add_member(lib: Library) -> None:
    member = lib.add_member(input("Name: "))
    print(f"  Added member #{member.member_id}: {member.name}")


def _ui_list_members(lib: Library) -> None:
    if not lib.members:
        print("  (no members)")
        return
    for m in lib.members.values():
        titles = [lib.books[l.book_id].title for l in m.loans if l.book_id in lib.books]
        print(f"  #{m.member_id} {m.name} -- borrowing: {titles or 'nothing'}")


def _ui_borrow(lib: Library) -> None:
    lib.borrow(_prompt_int("Member id: "), _prompt_int("Book id: "))
    print("  Borrowed.")


def _ui_return(lib: Library) -> None:
    lib.return_book(_prompt_int("Member id: "), _prompt_int("Book id: "))
    print("  Returned.")


if __name__ == "__main__":
    main()
