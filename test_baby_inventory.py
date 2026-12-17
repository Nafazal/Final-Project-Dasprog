import io
import tempfile
import unittest
from contextlib import redirect_stdout
from decimal import Decimal
from pathlib import Path
from unittest.mock import patch

from baby_inventory import CATEGORIES, Inventory, Item, _choose_menu


class InventoryTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.path = Path(self.directory.name) / "inventory.csv"
        self.inventory = Inventory(self.path)

    def tearDown(self):
        self.directory.cleanup()

    def test_add_update_delete_persist_text_file(self):
        item = Item("baju", "Baju Bayi", "Katun", Decimal("25000"))
        self.inventory.add(item)
        self.assertTrue(self.path.is_file())
        self.assertIn("Baju Bayi", self.path.read_text(encoding="utf-8"))
        self.assertEqual(Inventory(self.path).items, [item])

        updated = Item("mainan", "Boneka", "Lembut", Decimal("30000"))
        self.inventory.update(0, updated)
        self.assertEqual(Inventory(self.path).items, [updated])

        self.inventory.delete(0)
        self.assertEqual(Inventory(self.path).items, [])

    def test_accepts_all_required_categories(self):
        for category in CATEGORIES:
            self.inventory.add(Item(category, "Barang", "Deskripsi", Decimal("0")))
        self.assertEqual(
            [item.category for item in Inventory(self.path).items], list(CATEGORIES)
        )

    def test_rejects_invalid_category_and_negative_price(self):
        with self.assertRaises(ValueError):
            self.inventory.add(Item("lainnya", "Barang", "Deskripsi", Decimal("10")))
        with self.assertRaises(ValueError):
            self.inventory.add(Item("baju", "Barang", "Deskripsi", Decimal("-1")))

    def test_arrow_keys_move_selection_and_enter_selects(self):
        with patch("baby_inventory._read_key", side_effect=("down", "enter")):
            with redirect_stdout(io.StringIO()):
                self.assertEqual(_choose_menu(), "u")


if __name__ == "__main__":
    unittest.main()
