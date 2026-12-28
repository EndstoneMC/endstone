// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "endstone_python.h"

namespace py = pybind11;

namespace endstone::python {

void init_inventory(py::module_ &m, py::class_<ItemStack> &item_stack)
{
    py::native_enum<InventoryType>(m, "InventoryType", "enum.Enum")
        .value("UNKNOWN", InventoryType::Unknown)
        .value("INVENTORY", InventoryType::Inventory)
        .value("CONTAINER", InventoryType::Container)
        .value("WORKBENCH", InventoryType::Workbench)
        .value("FURNACE", InventoryType::Furnace)
        .value("ENCHANTMENT", InventoryType::Enchantment)
        .value("BREWING_STAND", InventoryType::BrewingStand)
        .value("ANVIL", InventoryType::Anvil)
        .value("DISPENSER", InventoryType::Dispenser)
        .value("DROPPER", InventoryType::Dropper)
        .value("HOPPER", InventoryType::Hopper)
        .value("CAULDRON", InventoryType::Cauldron)
        .value("MINECART_CHEST", InventoryType::MinecartChest)
        .value("MINECART_HOPPER", InventoryType::MinecartHopper)
        .value("HORSE", InventoryType::Horse)
        .value("BEACON", InventoryType::Beacon)
        .value("STRUCTURE_EDITOR", InventoryType::StructureEditor)
        .value("TRADE", InventoryType::Trade)
        .value("COMMAND_BLOCK", InventoryType::CommandBlock)
        .value("JUKEBOX", InventoryType::Jukebox)
        .value("ARMOR", InventoryType::Armor)
        .value("HAND", InventoryType::Hand)
        .value("COMPOUND_CREATOR", InventoryType::CompoundCreator)
        .value("ELEMENT_CONSTRUCTOR", InventoryType::ElementConstructor)
        .value("MATERIAL_REDUCER", InventoryType::MaterialReducer)
        .value("LAB_TABLE", InventoryType::LabTable)
        .value("LOOM", InventoryType::Loom)
        .value("LECTERN", InventoryType::Lectern)
        .value("GRINDSTONE", InventoryType::Grindstone)
        .value("BLAST_FURNACE", InventoryType::BlastFurnace)
        .value("SMOKER", InventoryType::Smoker)
        .value("STONECUTTER", InventoryType::Stonecutter)
        .value("CARTOGRAPHY", InventoryType::Cartography)
        .value("HUD", InventoryType::Hud)
        .value("JIGSAW_EDITOR", InventoryType::JigsawEditor)
        .value("SMITHING_TABLE", InventoryType::SmithingTable)
        .value("CHEST_BOAT", InventoryType::ChestBoat)
        .value("DECORATED_POT", InventoryType::DecoratedPot)
        .value("CRAFTER", InventoryType::Crafter)
        .value("DATA_DRIVEN_CONTAINER", InventoryType::DataDrivenContainer)
        .value("DISC_PRESS", InventoryType::DiscPress)
        .value("VIRTUAL_CONTAINER", InventoryType::VirtualContainer)
        .finalize();

    py::native_enum<EquipmentSlot>(m, "EquipmentSlot", "enum.Enum")
        .value("HAND", EquipmentSlot::Hand)
        .value("OFF_HAND", EquipmentSlot::OffHand)
        .value("FEET", EquipmentSlot::Feet)
        .value("LEGS", EquipmentSlot::Legs)
        .value("CHEST", EquipmentSlot::Chest)
        .value("HEAD", EquipmentSlot::Head)
        .value("BODY", EquipmentSlot::Body, "Only for certain entities such as horses and wolves.")
        .finalize();

    def_registry_type(py::class_<ItemType, py::smart_holder>(m, "ItemType", "Represents an item type."))
        .def_property_readonly_static(
            "AIR", [](const py::object &) { return ItemType::Air; }, "The identifier of the air item type.")
        .def_property_readonly("id", &ItemType::getId, "Return the identifier of this item type.")
        .def_property_readonly("translation_key", py::overload_cast<>(&ItemType::getTranslationKey, py::const_),
                               "Get the translation key, suitable for use in a translation component.")
        .def("get_translation_key", py::overload_cast<int>(&ItemType::getTranslationKey, py::const_),
             py::arg("data") = 0, "Get the translation key, suitable for use in a translation component.")
        .def_property_readonly("max_stack_size", &ItemType::getMaxStackSize,
                               "Gets the maximum amount of this item type that can be held in a stack.")
        .def_property_readonly("max_durability", &ItemType::getMaxDurability,
                               "Gets the maximum durability of this item type")
        .def("create_item_stack", py::overload_cast<int>(&ItemType::createItemStack, py::const_), py::arg("amount") = 1,
             "Constructs a new ItemStack with this item type.")
        .def_static("get", &ItemType::get, py::arg("name"), "Attempts to get the ItemType with the given name.");

    auto recipe_choice = py::class_<RecipeChoice, py::smart_holder>(m, "RecipeChoice", R"doc(
        Represents a potential item match within a recipe.

        All choices within a recipe must be satisfied for it to be craftable.
    )doc");
    recipe_choice.def("test", &RecipeChoice::test, py::arg("item"), R"doc(
        Checks whether an item satisfies this choice, as when crafting.

        A stack with enchantments or an item lock never satisfies a choice, and its name and lore are ignored.
    )doc");
    py::class_<RecipeChoice::ItemTypeChoice, RecipeChoice, py::smart_holder>(
        recipe_choice, "ItemTypeChoice",
        "Represents a choice that will be valid if the item type matches any of the item types in the set.")
        .def(py::init<std::vector<ItemTypeId>>(), py::arg("item_types"))
        .def_property_readonly("item_types", &RecipeChoice::ItemTypeChoice::getItemTypes,
                               "Gets the item types which satisfy this choice.");
    py::class_<RecipeChoice::ExactChoice, RecipeChoice, py::smart_holder>(recipe_choice, "ExactChoice", R"doc(
        Represents a choice that will be valid only if one of the stacks is matched by item type and data.

        The NBT of these stacks is ignored.
    )doc")
        .def(py::init<std::vector<ItemStack>>(), py::arg("choices"))
        .def_property_readonly("choices", &RecipeChoice::ExactChoice::getChoices,
                               "Gets the items which satisfy this choice.");
    py::class_<RecipeChoice::PredicateChoice, RecipeChoice, py::smart_holder>(recipe_choice, "PredicateChoice", R"doc(
        Represents a choice that will be valid only if an item matches the predicate of a server recipe, such as a
        Molang expression.
    )doc");

    py::class_<Recipe, py::smart_holder>(m, "Recipe", "Represents some type of crafting recipe.")
        .def_property_readonly("result", &Recipe::getResult, "Get the result of this recipe.");
    py::class_<CraftingRecipe, Recipe, py::smart_holder>(m, "CraftingRecipe",
                                                         "Represents a shaped or shapeless crafting recipe.")
        .def_property_readonly("id", &CraftingRecipe::getId, "Get the identifier of this recipe.");
    py::class_<ShapedRecipe, CraftingRecipe, py::smart_holder>(m, "ShapedRecipe",
                                                               "Represents a shaped (ie normal) crafting recipe.")
        .def(py::init<RecipeId, ItemStack>(), py::arg("id"), py::arg("result"))
        .def_property("shape", &ShapedRecipe::getShape, &ShapedRecipe::shape, R"doc(
            Gets or sets the rows of the shape.

            Each character represents a different ingredient; excluding space characters, which must be empty, exactly
            what each character represents is set separately.

            Raises:
                ValueError: If the rows are not 1 to 3 rows of 1 to 3 characters, all of the same length.
        )doc")
        .def("set_ingredient", &ShapedRecipe::setIngredient, py::arg("key"), py::arg("ingredient"),
             py::return_value_policy::reference, R"doc(
            Sets the `RecipeChoice` that a character in the recipe shape refers to.

            Args:
                key: The character that represents the ingredient in the shape.
                ingredient: The ingredient.

            Returns:
                The changed recipe, so you can chain calls.

            Raises:
                ValueError: If the key is a space character or does not appear in the shape.
        )doc")
        .def_property_readonly("choice_map", &ShapedRecipe::getChoiceMap, "Get a copy of the choice map.");
    py::class_<ShapelessRecipe, CraftingRecipe, py::smart_holder>(m, "ShapelessRecipe", R"doc(
        Represents a shapeless recipe, where the arrangement of the ingredients on the crafting grid does not matter.
    )doc")
        .def(py::init<RecipeId, ItemStack>(), py::arg("id"), py::arg("result"))
        .def("add_ingredient", &ShapelessRecipe::addIngredient, py::arg("ingredient"),
             py::return_value_policy::reference, R"doc(
            Adds the specified ingredient.

            Args:
                ingredient: The ingredient to add.

            Returns:
                The changed recipe, so you can chain calls.

            Raises:
                ValueError: If the recipe already has 9 ingredients.
        )doc")
        .def_property_readonly("choice_list", &ShapelessRecipe::getChoiceList, "Get the list of ingredient choices.");

    py::class_<ItemMeta, py::smart_holder>(m, "ItemMeta", "Represents the metadata of a generic item.")
        .def("clone", &ItemMeta::clone, "Creates a clone of the current metadata.")
        .def_property_readonly("has_display_name", &ItemMeta::hasDisplayName, "Checks for existence of a display name.")
        .def_property("display_name", &ItemMeta::getDisplayName, &ItemMeta::setDisplayName,
                      "Gets or sets the display name.")
        .def_property_readonly("has_lore", &ItemMeta::hasLore, "Checks for existence of lore.")
        .def_property("lore", &ItemMeta::getLore, &ItemMeta::setLore, "Gets or sets the lore for this item.")
        .def_property_readonly("has_damage", &ItemMeta::hasDamage, "Checks to see if this item has damage.")
        .def_property("damage", &ItemMeta::getDamage, &ItemMeta::setDamage, "Gets or sets the damage.")
        .def_property_readonly("has_enchants", &ItemMeta::hasEnchants, "Checks for the existence of any enchantments.")
        .def("has_enchant", &ItemMeta::hasEnchant, py::arg("id"), "Checks for existence of the specified enchantment.")
        .def("has_conflicting_enchant", &ItemMeta::hasConflictingEnchant, py::arg("id"),
             "Checks if the specified enchantment conflicts with any enchantments in this ItemMeta.")
        .def("get_enchant_level", &ItemMeta::getEnchantLevel, py::arg("id"),
             "Checks for the level of the specified enchantment.")
        .def_property_readonly("enchants", &ItemMeta::getEnchants, "Returns a copy the enchantments in this ItemMeta.")
        .def("add_enchant", &ItemMeta::addEnchant, py::arg("id"), py::arg("level"), py::arg("force") = false,
             "Adds the specified enchantment to this item meta.")
        .def("remove_enchant", &ItemMeta::removeEnchant, py::arg("id"),
             "Removes the specified enchantment from this item meta.")
        .def("remove_enchants", &ItemMeta::removeEnchants, "Removes all enchantments from this item meta.")
        .def_property_readonly("has_repair_cost", &ItemMeta::hasRepairCost,
                               "Checks to see if this item has a repair penalty.")
        .def_property("repair_cost", &ItemMeta::getRepairCost, &ItemMeta::setRepairCost,
                      "Gets or sets the repair penalty.")
        .def_property("is_unbreakable", &ItemMeta::isUnbreakable, &ItemMeta::setUnbreakable,
                      "Gets or sets the unbreakable tag. An unbreakable item will not lose durability.");

    py::class_<MapMeta, ItemMeta, py::smart_holder>(m, "MapMeta", "Represents the metadata for a map item.")
        .def_property_readonly("has_map_id", &MapMeta::hasMapId, "Checks for existence of a map ID number.")
        .def_property("map_id", &MapMeta::getMapId, &MapMeta::setMapId,
                      "Gets or sets the map ID. This is used to determine what map is displayed.")
        .def_property_readonly("has_map_view", &MapMeta::hasMapView, "Checks for existence of an associated map.")
        .def_property("map_view", &MapMeta::getMapView, &MapMeta::setMapView,
                      "Gets or sets the map view that is associated with this map item.");

    py::class_<WritableBookMeta, ItemMeta, py::smart_holder>(m, "WritableBookMeta",
                                                             "Represents the metadata for a writable book.")
        .def_property_readonly("has_pages", &WritableBookMeta::hasPages,
                               "Checks for the existence of pages in the book.")
        .def("get_page", &WritableBookMeta::getPage, py::arg("page"), "Gets the specified page in the book.")
        .def("set_page", &WritableBookMeta::setPage, py::arg("page"), py::arg("data"),
             "Sets the specified page in the book.")
        .def_property(
            "pages", &WritableBookMeta::getPages,
            [](WritableBookMeta &self, std::vector<std::string> pages) { self.setPages(std::move(pages)); },
            "Gets or sets all the pages in the book.")
        .def(
            "add_page",
            [](WritableBookMeta &self, const py::args &pages) {
                std::vector<std::string> list;
                list.reserve(pages.size());
                for (const auto &page : pages) {
                    list.push_back(page.cast<std::string>());
                }
                self.addPage(std::move(list));
            },
            "Adds new pages to the end of the book.")
        .def_property_readonly("page_count", &WritableBookMeta::getPageCount, "Gets the number of pages in the book.");

    auto book_meta = py::class_<BookMeta, WritableBookMeta, py::smart_holder>(
        m, "BookMeta", "Represents the metadata for a written book.");

    py::native_enum<BookMeta::Generation>(book_meta, "Generation", "enum.Enum",
                                          "Represents the generation (or level of copying) of a written book.")
        .value("ORIGINAL", BookMeta::Generation::Original, "Book written into a book-and-quill. Can be copied.")
        .value("COPY_OF_ORIGINAL", BookMeta::Generation::CopyOfOriginal, "Book that was copied from an original.")
        .value("COPY_OF_COPY", BookMeta::Generation::CopyOfCopy, "Book that was copied from a copy. Can't be copied.")
        .finalize();

    book_meta
        .def_property_readonly("has_title", &BookMeta::hasTitle, "Checks for the existence of a title in the book.")
        .def_property(
            "title", &BookMeta::getTitle,
            [](BookMeta &self, std::optional<std::string> title) {
                if (!self.setTitle(std::move(title))) {
                    throw std::invalid_argument("A book title is limited to 16 bytes.");
                }
            },
            "Gets or sets the title of the book. Raises ValueError for a title longer than 16 bytes.")
        .def_property_readonly("has_author", &BookMeta::hasAuthor, "Checks for the existence of an author in the book.")
        .def_property("author", &BookMeta::getAuthor, &BookMeta::setAuthor, "Gets or sets the author of the book.")
        .def_property_readonly("has_generation", &BookMeta::hasGeneration,
                               "Checks for the existence of generation level in the book.")
        .def_property("generation", &BookMeta::getGeneration, &BookMeta::setGeneration,
                      "Gets or sets the generation of the book.");

    py::class_<CrossbowMeta, ItemMeta, py::smart_holder>(m, "CrossbowMeta", "Represents the metadata for a crossbow.")
        .def_property_readonly("has_charged_projectile", &CrossbowMeta::hasChargedProjectile,
                               "Returns whether the crossbow has a charged projectile.")
        .def_property("charged_projectile", &CrossbowMeta::getChargedProjectile, &CrossbowMeta::setChargedProjectile,
                      "Gets or sets the charged projectile. Set to None to clear.");

    py::class_<ItemFactory>(m, "ItemFactory")
        .def("get_item_meta", &ItemFactory::getItemMeta, py::arg("type"),
             "This creates a new item meta for the item type.")
        .def("is_applicable", &ItemFactory::isApplicable, py::arg("meta"), py::arg("type"),
             "This method checks the item meta to confirm that it is applicable (no data lost if applied) to the "
             "specified ItemStack")
        .def("equals", &ItemFactory::equals, py::arg("meta1"), py::arg("meta2"),
             "This method is used to compare two ItemMeta objects.")
        .def("as_meta_for", &ItemFactory::asMetaFor, py::arg("meta"), py::arg("type"),
             "Returns an appropriate item meta for the specified item type.");

    item_stack
        .def(py::init([](ItemTypeId type, const int amount, const int data) {
                 if (const auto item = ItemType::get(type); !item) {
                     throw std::invalid_argument(std::format("Unknown item type: {}", type));
                 }
                 if (amount < 1 || amount > 0xff) {
                     throw std::invalid_argument(
                         std::format("Item stack amount must be between 1 to 255, got {}.", amount));
                 }
                 return ItemStack(type, amount, data);
             }),
             py::arg("type"), py::arg("amount") = 1, py::arg("data") = 0)
        .def_property(
            "type", &ItemStack::getType, [](ItemStack &self, const std::string &type) { self.setType(type); },
            py::return_value_policy::reference, "Gets or sets the type of this item.")
        .def_property("amount", &ItemStack::getAmount, &ItemStack::setAmount,
                      "Gets or sets the amount of items in this stack.")
        .def_property("data", &ItemStack::getData, &ItemStack::setData,
                      "Gets or sets the data for this stack of items.")
        .def_property_readonly("translation_key", &ItemStack::getTranslationKey,
                               "Get the translation key for this item.")
        .def_property_readonly("max_stack_size", &ItemStack::getMaxStackSize,
                               "Get the maximum stack size for this item.")
        .def("is_similar", &ItemStack::isSimilar, py::arg("other"),
             "Checks if the two stacks are equal, but does not consider stack size (amount).")
        .def_property(
            "item_meta", &ItemStack::getItemMeta,
            [](ItemStack &self, const Nullable<ItemMeta> &meta) {
                if (!self.setItemMeta(meta)) {
                    throw std::invalid_argument(
                        std::format("The item meta is not applicable to item type: {}.", self.getType()));
                }
            },
            "Gets a copy of the ItemMeta of this ItemStack, or sets it and raises if it is not applicable.")
        .def("set_item_meta", &ItemStack::setItemMeta, py::arg("meta"), "Set the ItemMeta of this ItemStack.")
        .def_property("nbt", &ItemStack::getNbt, &ItemStack::setNbt,
                      "Gets or sets the NBT compound tag of this item stack.")
        .def(py::self == py::self)
        .def(py::self != py::self)
        .def("__str__", [](const ItemStack &self) { return std::format("{}", self); });

    py::class_<Inventory, py::smart_holder>(m, "Inventory", "Interface to the various inventories.")
        .def_property_readonly("size", &Inventory::getSize, "Returns the size of the inventory")
        .def_property_readonly("max_stack_size", &Inventory::getMaxStackSize,
                               "Returns the maximum stack size for an ItemStack in this inventory.")
        .def("get_item", &Inventory::getItem, py::arg("index"),
             "Returns the ItemStack found in the slot at the given index")
        .def("set_item", &Inventory::setItem, py::arg("index"), py::arg("item"),
             "Stores the ItemStack at the given index of the inventory.")
        .def(
            "add_item",
            [](Inventory &self, const py::args &item) {
                std::vector<ItemStack> items;
                items.reserve(item.size());
                for (auto obj : item) {
                    items.push_back(obj.cast<ItemStack>());
                }
                return self.addItem(std::move(items));
            },
            "Stores the given ItemStacks in the inventory.\n"
            "This will try to fill existing stacks and empty slots as well as it can.\n\n"
            "The returned map contains what it couldn't store, where the key is the index, and the value is the "
            "ItemStack.\nIf all items are stored, it will return an empty dict.")
        .def(
            "remove_item",
            [](Inventory &self, const py::args &item) {
                std::vector<ItemStack> items;
                items.reserve(item.size());
                for (auto obj : item) {
                    items.push_back(obj.cast<ItemStack>());
                }
                return self.removeItem(std::move(items));
            },
            "Removes the given ItemStacks from the inventory.\n"
            "It will try to remove 'as much as possible' from the types and amounts you give as arguments.\n\n"
            "The returned HashMap contains what it couldn't remove, where the key is the index, and the value is the "
            "ItemStack.\nIf all the given ItemStacks are removed, it will return an empty dict.")
        .def_property("contents", &Inventory::getContents, &Inventory::setContents,
                      "Returns all ItemStacks from the inventory")
        .def("contains", py::overload_cast<const ItemStack &, int>(&Inventory::contains, py::const_),
             "Checks if the inventory contains at least the minimum amount specified of exactly matching ItemStacks.\n"
             "An ItemStack only counts if both the type and the amount of the stack match.",
             py::arg("item"), py::arg("amount"))
        .def("contains", py::overload_cast<const ItemStack &>(&Inventory::contains, py::const_),
             "Checks if the inventory contains any ItemStacks with the given ItemStack.\n"
             "This will only return true if both the type and the amount of the stack match.",
             py::arg("item"))
        .def("contains", py::overload_cast<ItemTypeId>(&Inventory::contains, py::const_),
             "Checks if the inventory contains any ItemStacks with the given ItemType.", py::arg("type"))
        .def("contains_at_least", py::overload_cast<const ItemStack &, int>(&Inventory::containsAtLeast, py::const_),
             "Checks if the inventory contains ItemStacks matching the given ItemStack whose amounts sum to at least "
             "the minimum amount specified.",
             py::arg("item"), py::arg("amount"))
        .def("contains_at_least", py::overload_cast<ItemTypeId, int>(&Inventory::containsAtLeast, py::const_),
             "Checks if the inventory contains any ItemStacks with the given ItemType, adding to at least the minimum "
             "amount specified.",
             py::arg("type"), py::arg("amount"))
        .def("all", py::overload_cast<const ItemStack &>(&Inventory::all, py::const_), py::arg("item"),
             "Finds all slots in the inventory containing any ItemStacks with the given ItemStack.\n"
             "This will only match slots if both the type and the amount of the stack match\n"
             "The returned map contains entries where, the key is the slot index, and the value is the "
             "ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.")
        .def("all", py::overload_cast<ItemTypeId>(&Inventory::all, py::const_), py::arg("type"),
             "Finds all slots in the inventory containing any ItemStacks with the given ItemType.\n"
             "The returned map contains entries where, the key is the slot index, and the value is the "
             "ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.")
        .def("first", py::overload_cast<const ItemStack &>(&Inventory::first, py::const_), py::arg("item"),
             "Returns the first slot in the inventory containing an ItemStack with the given stack.\n"
             "This will only match slots if both the type and the amount of the stack match\n"
             "The returned map contains entries where, the key is the slot index, and the value is the "
             "ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.")
        .def("first", py::overload_cast<ItemTypeId>(&Inventory::first, py::const_), py::arg("type"),
             "Finds the first slot in the inventory containing an ItemStack with the given ItemType.\n"
             "The returned map contains entries where, the key is the slot index, and the value is the "
             "ItemStack in that slot. If no matching ItemStack is found, an empty dict is returned.")
        .def_property_readonly("first_empty", &Inventory::firstEmpty, "Returns the first empty Slot.")
        .def_property_readonly("is_empty", &Inventory::isEmpty,
                               " Check whether this inventory is empty. An inventory is considered to be empty if "
                               "there are no ItemStacks in any slot of this inventory.")
        .def("remove", py::overload_cast<const ItemStack &>(&Inventory::remove), py::arg("item"),
             "Removes all stacks in the inventory matching the given stack.\n"
             "This will only match a slot if both the type and the amount of the stack match")
        .def("remove", py::overload_cast<ItemTypeId>(&Inventory::remove), py::arg("type"),
             "Removes all stacks in the inventory matching the given ItemType.")
        .def("clear", py::overload_cast<int>(&Inventory::clear), py::arg("index"),
             "Clears out a particular slot in the index.")
        .def("clear", py::overload_cast<>(&Inventory::clear), "Clears out the whole Inventory.")
        .def("__len__", &Inventory::getSize, "Returns the size of the inventory")
        .def(
            "__getitem__",
            [](const Inventory &self, int index) {
                if (index < 0 || index >= self.getSize()) {
                    throw py::index_error("inventory index out of range");
                }
                return self.getItem(index);
            },
            py::arg("index"), "Returns the ItemStack found in the slot at the given index")
        .def(
            "__setitem__",
            [](Inventory &self, int index, std::optional<ItemStack> item) {
                if (index < 0 || index >= self.getSize()) {
                    throw py::index_error("inventory index out of range");
                }
                self.setItem(index, std::move(item));
            },
            py::arg("index"), py::arg("item"), "Stores the ItemStack at the given index of the inventory.")
        .def(
            "__iter__", [](const Inventory &self) { return py::iter(py::cast(self.getContents())); },
            "Iterates over every slot of the inventory. Empty slots are `None`.")
        .def("__contains__", py::overload_cast<const ItemStack &>(&Inventory::contains, py::const_),
             "Checks if the inventory contains any ItemStacks with the given ItemStack.", py::arg("item"))
        .def("__contains__", py::overload_cast<ItemTypeId>(&Inventory::contains, py::const_),
             "Checks if the inventory contains any ItemStacks with the given ItemType.", py::arg("type"));

    py::class_<PlayerInventory, Inventory, py::smart_holder>(
        m, "PlayerInventory",
        "Interface to the inventory of a Player, including the four armor slots and any extra slots.")
        .def_property("helmet", &PlayerInventory::getHelmet, &PlayerInventory::setHelmet,
                      "Gets or sets the ItemStack in the helmet slot")
        .def_property("chestplate", &PlayerInventory::getChestplate, &PlayerInventory::setChestplate,
                      "Gets or sets the ItemStack in the chestplate slot")
        .def_property("leggings", &PlayerInventory::getLeggings, &PlayerInventory::setLeggings,
                      "Gets or sets the ItemStack in the leg slot")
        .def_property("boots", &PlayerInventory::getBoots, &PlayerInventory::setBoots,
                      "Gets or sets the ItemStack in the boots slot")
        .def_property("item_in_main_hand", &PlayerInventory::getItemInMainHand, &PlayerInventory::setItemInMainHand,
                      "Gets or sets the item the player is currently holding in their main hand.")
        .def_property("item_in_off_hand", &PlayerInventory::getItemInOffHand, &PlayerInventory::setItemInOffHand,
                      "Gets or sets the item the player is currently holding in their off hand.")
        .def_property("held_item_slot", &PlayerInventory::getHeldItemSlot, &PlayerInventory::setHeldItemSlot,
                      "Gets or sets the slot number of the currently held item");
}

}  // namespace endstone::python
