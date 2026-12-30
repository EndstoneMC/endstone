import lazy_loader as lazy

__getattr__, __dir__, __all__ = lazy.attach(
    "endstone._python",
    submod_attrs={
        "inventory": [
            "BlastingRecipe",
            "BookMeta",
            "CampfireRecipe",
            "CookingRecipe",
            "CraftingRecipe",
            "CrossbowMeta",
            "EquipmentSlot",
            "FurnaceRecipe",
            "Inventory",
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
            "SmokingRecipe",
            "WritableBookMeta",
        ],
    },
)
