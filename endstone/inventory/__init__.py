import lazy_loader as lazy

__getattr__, __dir__, __all__ = lazy.attach(
    "endstone._python",
    submod_attrs={
        "inventory": [
            "BookMeta",
            "CraftingRecipe",
            "CrossbowMeta",
            "EquipmentSlot",
            "Inventory",
            "InventoryType",
            "ItemFactory",
            "ItemMeta",
            "ItemStack",
            "ItemType",
            "MapMeta",
            "PlayerInventory",
            "Recipe",
            "RecipeChoice",
            "ShapedRecipe",
            "ShapelessRecipe",
            "WritableBookMeta",
        ],
    },
)
