"""
Mini Battle RPG -- OBJECT-ORIENTED version (ISE102).

This is the "after" half of the refactor. The same game as rpg_procedural.py,
but now:
  * State and behaviour live together inside classes (encapsulation).
  * A base Fighter class is specialised by Hero and Enemy (inheritance).
  * Damage/heal rules exist in exactly one place (no duplication).
  * Adding a new enemy type is a two-line subclass, not a rewrite.

Talking points for your report: cohesion, the single-responsibility principle,
and how polymorphism (each fighter's take_turn) removes branching logic.

Run:  python3 rpg_oop.py
"""

from __future__ import annotations
import random


class Fighter:
    """Base class holding shared state and combat rules."""

    def __init__(self, name: str, hp: int, attack_power: int) -> None:
        self.name = name
        self.max_hp = hp
        self.hp = hp
        self.attack_power = attack_power

    @property
    def is_alive(self) -> bool:
        return self.hp > 0

    def take_damage(self, amount: int) -> None:
        self.hp = max(0, self.hp - amount)

    def attack(self, target: "Fighter") -> None:
        damage = max(0, random.randint(self.attack_power - 2, self.attack_power + 2))
        target.take_damage(damage)
        print(f"{self.name} hits {target.name} for {damage} damage.")

    def heal(self) -> None:
        amount = random.randint(8, 15)
        self.hp = min(self.max_hp, self.hp + amount)
        print(f"{self.name} heals {amount} HP.")

    def status(self) -> str:
        return f"{self.name}: {self.hp}/{self.max_hp} HP"


class Hero(Fighter):
    """Player-controlled fighter -- chooses actions from input."""

    def take_turn(self, enemy: Fighter) -> None:
        choice = input("(a)ttack or (h)eal? ").strip().lower()
        if choice == "h":
            self.heal()
        else:
            self.attack(enemy)


class Enemy(Fighter):
    """AI-controlled fighter -- simple rule-based behaviour."""

    def take_turn(self, hero: Fighter) -> None:
        # Heal when badly hurt, otherwise attack. Trivial to make smarter later.
        if self.hp < self.max_hp * 0.25 and random.random() < 0.5:
            self.heal()
        else:
            self.attack(hero)


class Goblin(Enemy):
    def __init__(self) -> None:
        super().__init__("Goblin", hp=30, attack_power=6)


class Ogre(Enemy):
    def __init__(self) -> None:
        super().__init__("Ogre", hp=55, attack_power=9)


class Battle:
    """Orchestrates the turn loop between a hero and an enemy."""

    def __init__(self, hero: Hero, enemy: Enemy) -> None:
        self.hero = hero
        self.enemy = enemy

    def run(self) -> None:
        print(f"\nA wild {self.enemy.name} appears!")
        turn = 0
        while self.hero.is_alive and self.enemy.is_alive:
            turn += 1
            print(f"\n-- Turn {turn} --")
            print(f"  {self.hero.status()}    {self.enemy.status()}")
            self.hero.take_turn(self.enemy)
            if self.enemy.is_alive:
                self.enemy.take_turn(self.hero)
        winner = self.hero if self.hero.is_alive else self.enemy
        print(f"\n{winner.name} wins the battle!")


def main() -> None:
    print("=== Mini Battle RPG (OOP) ===")
    name = input("Name your hero: ").strip() or "Hero"
    hero = Hero(name, hp=40, attack_power=8)
    enemy = random.choice([Goblin(), Ogre()])  # polymorphism in action
    Battle(hero, enemy).run()


if __name__ == "__main__":
    main()
