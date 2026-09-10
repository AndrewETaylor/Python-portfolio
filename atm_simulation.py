"""
ATM / Banking Simulation -- ISE102.

The point of this project is verification & validation: the software must
behave correctly against its requirements and refuse invalid input. Every
operation is guarded, and a transaction history records what happened.

Requirements exercised:
  * PIN authentication with a lockout after repeated failures.
  * Deposit / withdraw with overdraft and non-negative-amount checks.
  * Running balance and an auditable transaction log.

Run:  python3 atm_simulation.py   (demo PIN is 1234)
"""

from __future__ import annotations
from dataclasses import dataclass, field
from datetime import datetime


@dataclass
class Transaction:
    kind: str
    amount: float
    balance_after: float
    timestamp: str = field(default_factory=lambda: datetime.now().isoformat(timespec="seconds"))


class Account:
    """A single bank account with validation baked into every operation."""

    def __init__(self, owner: str, pin: str, opening_balance: float = 0.0) -> None:
        self._owner = owner
        self._pin = pin
        self._balance = opening_balance
        self._history: list[Transaction] = []

    # ---- authentication ---------------------------------------------------- #
    def check_pin(self, pin: str) -> bool:
        return pin == self._pin

    # ---- operations -------------------------------------------------------- #
    @property
    def balance(self) -> float:
        return self._balance

    def deposit(self, amount: float) -> None:
        if amount <= 0:
            raise ValueError("Deposit amount must be positive.")
        self._balance += amount
        self._history.append(Transaction("deposit", amount, self._balance))

    def withdraw(self, amount: float) -> None:
        if amount <= 0:
            raise ValueError("Withdrawal amount must be positive.")
        if amount > self._balance:
            raise ValueError("Insufficient funds.")
        self._balance -= amount
        self._history.append(Transaction("withdraw", amount, self._balance))

    def history(self) -> list[Transaction]:
        return list(self._history)


def _prompt_amount(message: str) -> float:
    while True:
        raw = input(message).strip()
        try:
            value = float(raw)
        except ValueError:
            print("  Enter a valid number (e.g. 50 or 20.50).")
            continue
        if value <= 0:
            print("  Amount must be greater than zero.")
            continue
        return round(value, 2)


def authenticate(account: Account, max_attempts: int = 3) -> bool:
    for attempt in range(1, max_attempts + 1):
        pin = input("Enter PIN: ").strip()
        if account.check_pin(pin):
            return True
        remaining = max_attempts - attempt
        print(f"  Incorrect PIN. {remaining} attempt(s) left.")
    print("Card locked. Please contact your bank.")
    return False


def main() -> None:
    # Demo account -- in a real system this would come from a database.
    account = Account(owner="Alex", pin="1234", opening_balance=100.0)

    print("=== ATM Simulation ===")
    if not authenticate(account):
        return

    while True:
        print(f"\nBalance: ${account.balance:.2f}")
        print("  1. Deposit\n  2. Withdraw\n  3. Transaction history\n  0. Exit")
        choice = input("Choose: ").strip()
        try:
            if choice == "1":
                account.deposit(_prompt_amount("Amount to deposit: $"))
                print("  Deposit successful.")
            elif choice == "2":
                account.withdraw(_prompt_amount("Amount to withdraw: $"))
                print("  Please take your cash.")
            elif choice == "3":
                _print_history(account)
            elif choice == "0":
                print("Thank you for banking with us.")
                return
            else:
                print("  Unknown option.")
        except ValueError as err:
            print(f"  Declined: {err}")


def _print_history(account: Account) -> None:
    records = account.history()
    if not records:
        print("  (no transactions yet)")
        return
    print("  --- Transaction history ---")
    for t in records:
        sign = "+" if t.kind == "deposit" else "-"
        print(f"  {t.timestamp}  {t.kind:8} {sign}${t.amount:>8.2f}  "
              f"-> ${t.balance_after:.2f}")


if __name__ == "__main__":
    main()
