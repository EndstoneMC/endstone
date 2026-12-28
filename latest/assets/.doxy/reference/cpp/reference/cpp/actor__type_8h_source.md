

# File actor\_type.h

[**File List**](files.md) **>** [**actor**](dir_dd7779a583e02d88c9a89a2c881c3946.md) **>** [**actor\_type.h**](actor__type_8h.md)

[Go to the documentation of this file](actor__type_8h.md)


```C++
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

#pragma once

#include "endstone/registry.h"

namespace endstone {

class ActorType;
using ActorTypeId = Identifier<ActorType>;
class ActorType : public Registry<ActorType>::Type {
public:
    static inline const auto Allay = ActorTypeId::minecraft("allay");
    static inline const auto Armadillo = ActorTypeId::minecraft("armadillo");
    static inline const auto Axolotl = ActorTypeId::minecraft("axolotl");
    static inline const auto Bat = ActorTypeId::minecraft("bat");
    static inline const auto Bee = ActorTypeId::minecraft("bee");
    static inline const auto Camel = ActorTypeId::minecraft("camel");
    static inline const auto CamelHusk = ActorTypeId::minecraft("camel_husk");
    static inline const auto Cat = ActorTypeId::minecraft("cat");
    static inline const auto Chicken = ActorTypeId::minecraft("chicken");
    static inline const auto Cod = ActorTypeId::minecraft("cod");
    static inline const auto CopperGolem = ActorTypeId::minecraft("copper_golem");
    static inline const auto Cow = ActorTypeId::minecraft("cow");
    static inline const auto Dolphin = ActorTypeId::minecraft("dolphin");
    static inline const auto Donkey = ActorTypeId::minecraft("donkey");
    static inline const auto Fox = ActorTypeId::minecraft("fox");
    static inline const auto Frog = ActorTypeId::minecraft("frog");
    static inline const auto GlowSquid = ActorTypeId::minecraft("glow_squid");
    static inline const auto Goat = ActorTypeId::minecraft("goat");
    static inline const auto HappyGhast = ActorTypeId::minecraft("happy_ghast");
    static inline const auto Hoglin = ActorTypeId::minecraft("hoglin");
    static inline const auto Horse = ActorTypeId::minecraft("horse");
    static inline const auto IronGolem = ActorTypeId::minecraft("iron_golem");
    static inline const auto Llama = ActorTypeId::minecraft("llama");
    static inline const auto Mooshroom = ActorTypeId::minecraft("mooshroom");
    static inline const auto Mule = ActorTypeId::minecraft("mule");
    static inline const auto Nautilus = ActorTypeId::minecraft("nautilus");
    static inline const auto Ocelot = ActorTypeId::minecraft("ocelot");
    static inline const auto Panda = ActorTypeId::minecraft("panda");
    static inline const auto Parrot = ActorTypeId::minecraft("parrot");
    static inline const auto Pig = ActorTypeId::minecraft("pig");
    static inline const auto PolarBear = ActorTypeId::minecraft("polar_bear");
    static inline const auto Pufferfish = ActorTypeId::minecraft("pufferfish");
    static inline const auto Rabbit = ActorTypeId::minecraft("rabbit");
    static inline const auto Salmon = ActorTypeId::minecraft("salmon");
    static inline const auto Sheep = ActorTypeId::minecraft("sheep");
    static inline const auto SkeletonHorse = ActorTypeId::minecraft("skeleton_horse");
    static inline const auto Sniffer = ActorTypeId::minecraft("sniffer");
    static inline const auto SnowGolem = ActorTypeId::minecraft("snow_golem");
    static inline const auto Squid = ActorTypeId::minecraft("squid");
    static inline const auto Strider = ActorTypeId::minecraft("strider");
    static inline const auto Tadpole = ActorTypeId::minecraft("tadpole");
    static inline const auto TraderLlama = ActorTypeId::minecraft("trader_llama");
    static inline const auto Tropicalfish = ActorTypeId::minecraft("tropicalfish");
    static inline const auto Turtle = ActorTypeId::minecraft("turtle");
    static inline const auto WanderingTrader = ActorTypeId::minecraft("wandering_trader");
    static inline const auto Wolf = ActorTypeId::minecraft("wolf");
    static inline const auto ZombieHorse = ActorTypeId::minecraft("zombie_horse");
    static inline const auto Blaze = ActorTypeId::minecraft("blaze");
    static inline const auto Bogged = ActorTypeId::minecraft("bogged");
    static inline const auto Breeze = ActorTypeId::minecraft("breeze");
    static inline const auto CaveSpider = ActorTypeId::minecraft("cave_spider");
    static inline const auto Creaking = ActorTypeId::minecraft("creaking");
    static inline const auto Creeper = ActorTypeId::minecraft("creeper");
    static inline const auto Drowned = ActorTypeId::minecraft("drowned");
    static inline const auto ElderGuardian = ActorTypeId::minecraft("elder_guardian");
    static inline const auto ElderGuardianGhost = ActorTypeId::minecraft("elder_guardian_ghost");
    static inline const auto Enderman = ActorTypeId::minecraft("enderman");
    static inline const auto Endermite = ActorTypeId::minecraft("endermite");
    static inline const auto EvocationIllager = ActorTypeId::minecraft("evocation_illager");
    static inline const auto Frostbite = ActorTypeId::minecraft("frostbite");
    static inline const auto Ghast = ActorTypeId::minecraft("ghast");
    static inline const auto Guardian = ActorTypeId::minecraft("guardian");
    static inline const auto Husk = ActorTypeId::minecraft("husk");
    static inline const auto MagmaCube = ActorTypeId::minecraft("magma_cube");
    static inline const auto Parched = ActorTypeId::minecraft("parched");
    static inline const auto Phantom = ActorTypeId::minecraft("phantom");
    static inline const auto Piglin = ActorTypeId::minecraft("piglin");
    static inline const auto PiglinBrute = ActorTypeId::minecraft("piglin_brute");
    static inline const auto Pillager = ActorTypeId::minecraft("pillager");
    static inline const auto Ravager = ActorTypeId::minecraft("ravager");
    static inline const auto Shulker = ActorTypeId::minecraft("shulker");
    static inline const auto Silverfish = ActorTypeId::minecraft("silverfish");
    static inline const auto Skeleton = ActorTypeId::minecraft("skeleton");
    static inline const auto Slime = ActorTypeId::minecraft("slime");
    static inline const auto Spider = ActorTypeId::minecraft("spider");
    static inline const auto Stray = ActorTypeId::minecraft("stray");
    static inline const auto SulfurCube = ActorTypeId::minecraft("sulfur_cube");
    static inline const auto Vex = ActorTypeId::minecraft("vex");
    static inline const auto Vindicator = ActorTypeId::minecraft("vindicator");
    static inline const auto Warden = ActorTypeId::minecraft("warden");
    static inline const auto Witch = ActorTypeId::minecraft("witch");
    static inline const auto Wither = ActorTypeId::minecraft("wither");
    static inline const auto WitherSkeleton = ActorTypeId::minecraft("wither_skeleton");
    static inline const auto Zoglin = ActorTypeId::minecraft("zoglin");
    static inline const auto Zombie = ActorTypeId::minecraft("zombie");
    static inline const auto ZombieNautilus = ActorTypeId::minecraft("zombie_nautilus");
    static inline const auto ZombiePigman = ActorTypeId::minecraft("zombie_pigman");
    static inline const auto ZombieVillager = ActorTypeId::minecraft("zombie_villager");
    static inline const auto ZombieVillagerV2 = ActorTypeId::minecraft("zombie_villager_v2");
    static inline const auto Villager = ActorTypeId::minecraft("villager");
    static inline const auto VillagerV2 = ActorTypeId::minecraft("villager_v2");
    static inline const auto Agent = ActorTypeId::minecraft("agent");
    static inline const auto ArmorStand = ActorTypeId::minecraft("armor_stand");
    static inline const auto EnderDragon = ActorTypeId::minecraft("ender_dragon");
    static inline const auto Npc = ActorTypeId::minecraft("npc");
    static inline const auto Player = ActorTypeId::minecraft("player");
    static inline const auto TripodCamera = ActorTypeId::minecraft("tripod_camera");
    static inline const auto AreaEffectCloud = ActorTypeId::minecraft("area_effect_cloud");
    static inline const auto Arrow = ActorTypeId::minecraft("arrow");
    static inline const auto Balloon = ActorTypeId::minecraft("balloon");
    static inline const auto Boat = ActorTypeId::minecraft("boat");
    static inline const auto BreezeWindChargeProjectile = ActorTypeId::minecraft("breeze_wind_charge_projectile");
    static inline const auto ChestBoat = ActorTypeId::minecraft("chest_boat");
    static inline const auto ChestMinecart = ActorTypeId::minecraft("chest_minecart");
    static inline const auto CommandBlockMinecart = ActorTypeId::minecraft("command_block_minecart");
    static inline const auto Cushion = ActorTypeId::minecraft("cushion");
    static inline const auto DragonFireball = ActorTypeId::minecraft("dragon_fireball");
    static inline const auto Egg = ActorTypeId::minecraft("egg");
    static inline const auto EnderCrystal = ActorTypeId::minecraft("ender_crystal");
    static inline const auto EnderPearl = ActorTypeId::minecraft("ender_pearl");
    static inline const auto EvocationFang = ActorTypeId::minecraft("evocation_fang");
    static inline const auto EyeOfEnderSignal = ActorTypeId::minecraft("eye_of_ender_signal");
    static inline const auto FallingBlock = ActorTypeId::minecraft("falling_block");
    static inline const auto Fireball = ActorTypeId::minecraft("fireball");
    static inline const auto FireworksRocket = ActorTypeId::minecraft("fireworks_rocket");
    static inline const auto FishingHook = ActorTypeId::minecraft("fishing_hook");
    static inline const auto HopperMinecart = ActorTypeId::minecraft("hopper_minecart");
    static inline const auto IceBall = ActorTypeId::minecraft("ice_ball");
    static inline const auto IceBomb = ActorTypeId::minecraft("ice_bomb");
    static inline const auto Item = ActorTypeId::minecraft("item");
    static inline const auto LeashKnot = ActorTypeId::minecraft("leash_knot");
    static inline const auto LightningBolt = ActorTypeId::minecraft("lightning_bolt");
    static inline const auto LingeringPotion = ActorTypeId::minecraft("lingering_potion");
    static inline const auto LlamaSpit = ActorTypeId::minecraft("llama_spit");
    static inline const auto Minecart = ActorTypeId::minecraft("minecart");
    static inline const auto OminousItemSpawner = ActorTypeId::minecraft("ominous_item_spawner");
    static inline const auto Painting = ActorTypeId::minecraft("painting");
    static inline const auto ShulkerBullet = ActorTypeId::minecraft("shulker_bullet");
    static inline const auto SmallFireball = ActorTypeId::minecraft("small_fireball");
    static inline const auto Snowball = ActorTypeId::minecraft("snowball");
    static inline const auto SplashPotion = ActorTypeId::minecraft("splash_potion");
    static inline const auto ThrownTrident = ActorTypeId::minecraft("thrown_trident");
    static inline const auto Tnt = ActorTypeId::minecraft("tnt");
    static inline const auto TntMinecart = ActorTypeId::minecraft("tnt_minecart");
    static inline const auto WindChargeProjectile = ActorTypeId::minecraft("wind_charge_projectile");
    static inline const auto WitherSkull = ActorTypeId::minecraft("wither_skull");
    static inline const auto WitherSkullDangerous = ActorTypeId::minecraft("wither_skull_dangerous");
    static inline const auto XpBottle = ActorTypeId::minecraft("xp_bottle");
    static inline const auto XpOrb = ActorTypeId::minecraft("xp_orb");
};
}  // namespace endstone
```


