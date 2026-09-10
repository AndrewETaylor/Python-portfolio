"""
Mini Battle RPG -- PROCEDURAL version (ISE102).

This is the "before" half of the procedural -> OOP refactor the subject
teaches. Everything is functions operating on dictionaries and shared state.
Compare it side by side with rpg_oop.py to discuss encapsulation, cohesion,
and why the OOP version is easier to extend.

Run:  python3 rpg_procedural.py
"""

import random


def make_fighter(name, hp, attack):
    """A 'fighter' is just a dictionary here -- no encapsulation."""
    return {"name": name, "hp": hp, "max_hp": hp, "attack": attack}


def is_alive(fighter):
    return fighter["hp"] > 0


def take_damage(fighter, amount):
    fighter["hp"] = max(0, fighter["hp"] - amount)


def attack(attacker, defender):
    # Damage logic is duplicated wherever we need it -- a maintenance risk.
    damage = random.randint(attacker["attack"] - 2, attacker["attack"] + 2)
    damage = max(0, damage)
    take_damage(defender, damage)
    print(f"{attacker['name']} hits {defender['name']} for {damage} damage.")


def print_status(hero, enemy):
    print(f"  {hero['name']}: {hero['hp']}/{hero['max_hp']} HP    "
          f"{enemy['name']}: {enemy['hp']}/{enemy['max_hp']} HP")


def battle(hero, enemy):
    print(f"\nA wild {enemy['name']} appears!")
    turn = 0
    while is_alive(hero) and is_alive(enemy):
        turn += 1
        print(f"\n-- Turn {turn} --")
        print_status(hero, enemy)
        choice = input("(a)ttack or (h)eal? ").strip().lower()
        if choice == "h":
            heal = random.randint(8, 15)
            hero["hp"] = min(hero["max_hp"], hero["hp"] + heal)
            print(f"{hero['name']} heals {heal} HP.")
        else:
            attack(hero, enemy)
        if is_alive(enemy):
            attack(enemy, hero)
    winner = hero if is_alive(hero) else enemy
    print(f"\n{winner['name']} wins the battle!")


def main():
    print("=== Mini Battle RPG (procedural) ===")
    name = input("Name your hero: ").strip() or "Hero"
    hero = make_fighter(name, hp=40, attack=8)
    enemy = make_fighter("Goblin", hp=30, attack=6)
    battle(hero, enemy)


if __name__ == "__main__":
    main()
