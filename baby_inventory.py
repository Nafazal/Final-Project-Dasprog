import csv
import os
import sys
from dataclasses import dataclass
from decimal import Decimal, InvalidOperation
from pathlib import Path


CATEGORIES = ("baju", "diapers", "maternity", "mainan", "asesories")
DATA_FILE = Path(__file__).with_name("inventory.csv")


@dataclass
class Item:
    category: str
    name: str
    description: str
    price: Decimal


class Inventory:
    def __init__(self, path=DATA_FILE):
        self.path = Path(path)
        self.items = []
        self.load()

    def load(self):
        if not self.path.exists():
            return
        with self.path.open("r", newline="", encoding="utf-8") as file:
            for row in csv.DictReader(file):
                self.items.append(
                    Item(
                        row["category"],
                        row["name"],
                        row["description"],
                        Decimal(row["price"]),
                    )
                )

    def save(self):
        with self.path.open("w", newline="", encoding="utf-8") as file:
            writer = csv.DictWriter(
                file, fieldnames=("category", "name", "description", "price")
            )
            writer.writeheader()
            for item in self.items:
                writer.writerow(
                    {
                        "category": item.category,
                        "name": item.name,
                        "description": item.description,
                        "price": str(item.price),
                    }
                )

    def add(self, item):
        self._validate(item)
        self.items.append(item)
        self.save()

    def update(self, index, item):
        self._validate(item)
        self.items[index] = item
        self.save()

    def delete(self, index):
        del self.items[index]
        self.save()

    @staticmethod
    def _validate(item):
        if item.category not in CATEGORIES:
            raise ValueError("Kelompok menu tidak valid.")
        if not item.name.strip():
            raise ValueError("Nama menu tidak boleh kosong.")
        if not item.description.strip():
            raise ValueError("Deskripsi menu tidak boleh kosong.")
        if not item.price.is_finite() or item.price < 0:
            raise ValueError("Harga harus berupa angka nol atau lebih.")


def _read_key():
    if not sys.stdin.isatty():
        return input("Pilih menu: ").strip()[:1].lower()

    if os.name == "nt":
        import msvcrt

        key = msvcrt.getch()
        if key in (b"\x00", b"\xe0"):
            return {"H": "up", "P": "down"}.get(msvcrt.getch().decode(), "")
        if key in (b"\r", b"\n"):
            return "enter"
        return key.decode(errors="ignore").lower()

    import termios
    import tty

    descriptor = sys.stdin.fileno()
    previous = termios.tcgetattr(descriptor)
    try:
        tty.setraw(descriptor)
        key = sys.stdin.read(1)
        if key == "\x1b":
            sequence = sys.stdin.read(2)
            return {"\x1b[A": "up", "\x1b[B": "down"}.get("\x1b" + sequence, "")
        if key in ("\r", "\n"):
            return "enter"
        return key.lower()
    finally:
        termios.tcsetattr(descriptor, termios.TCSADRAIN, previous)


def _choose_menu():
    options = (
        ("t", "Tambah Data"),
        ("u", "Ubah Data"),
        ("h", "Hapus Data"),
        ("l", "Tampilkan Data"),
        ("k", "Keluar"),
    )
    selected = 0
    while True:
        print("\033[2J\033[HMenu Inventory Perlengkapan Bayi")
        for index, (shortcut, label) in enumerate(options):
            line = f"[{shortcut.upper()}] {label}"
            print(f"\033[7m> {line}\033[0m" if index == selected else f"  {line}")

        key = _read_key()
        if key == "up":
            selected = (selected - 1) % len(options)
        elif key == "down":
            selected = (selected + 1) % len(options)
        elif key == "enter":
            return options[selected][0]
        elif key in {shortcut for shortcut, _ in options}:
            return key


def _prompt_item(existing=None):
    print("Kelompok menu:")
    for index, category in enumerate(CATEGORIES, start=1):
        print(f"{index}. {category}")
    while True:
        value = input("Pilih kelompok (nomor atau nama): ").strip().lower()
        if existing and not value:
            category = existing.category
            break
        if value in CATEGORIES:
            category = value
            break
        if value.isdigit() and 1 <= int(value) <= len(CATEGORIES):
            category = CATEGORIES[int(value) - 1]
            break
        print("Kelompok tidak valid.")

    name = input(f"Nama menu [{existing.name if existing else ''}]: ").strip()
    if existing and not name:
        name = existing.name
    while not name:
        print("Nama menu tidak boleh kosong.")
        name = input("Nama menu: ").strip()

    description = input(
        f"Deskripsi menu [{existing.description if existing else ''}]: "
    ).strip()
    if existing and not description:
        description = existing.description
    while not description:
        print("Deskripsi menu tidak boleh kosong.")
        description = input("Deskripsi menu: ").strip()

    while True:
        value = input(
            f"Harga [{existing.price if existing else ''}]: "
        ).strip()
        if existing and not value:
            price = existing.price
            break
        try:
            price = Decimal(value)
            if price.is_finite() and price >= 0:
                break
        except InvalidOperation:
            pass
        print("Harga harus berupa angka nol atau lebih.")

    return Item(category, name, description, price)


def _select_item(inventory):
    if not inventory.items:
        print("Belum ada data menu.")
        return None
    _show_items(inventory)
    while True:
        value = input("Pilih nomor menu (0 untuk batal): ").strip()
        if value == "0":
            return None
        if value.isdigit() and 1 <= int(value) <= len(inventory.items):
            return int(value) - 1
        print("Nomor menu tidak valid.")


def _show_items(inventory):
    if not inventory.items:
        print("Belum ada data menu.")
        return
    print("\nDaftar Menu")
    for index, item in enumerate(inventory.items, start=1):
        print(
            f"{index}. [{item.category}] {item.name} — {item.description} "
            f"— Rp{item.price}"
        )


def main():
    inventory = Inventory()
    while True:
        choice = _choose_menu()
        if choice == "t":
            inventory.add(_prompt_item())
            print("Data berhasil ditambahkan.")
        elif choice == "u":
            index = _select_item(inventory)
            if index is not None:
                inventory.update(index, _prompt_item(inventory.items[index]))
                print("Data berhasil diubah.")
        elif choice == "h":
            index = _select_item(inventory)
            if index is not None:
                if input("Hapus data ini? (y/N): ").strip().lower() == "y":
                    inventory.delete(index)
                    print("Data berhasil dihapus.")
        elif choice == "l":
            _show_items(inventory)
        else:
            return
        input("\nTekan Enter untuk kembali ke menu...")


if __name__ == "__main__":
    main()
