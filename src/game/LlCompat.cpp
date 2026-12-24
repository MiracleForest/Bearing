#include "game/LlCompat.h"

#include "mc/util/VariantParameterList.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/item/Item.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/ItemTag.h"
#include "mc/world/item/VanillaItemTags.h"
#include "mc/world/item/crafting/Recipe.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/block/actor/FurnaceBlockActor.h"
#include "mc/world/phys/AABB.h"

#if BR_LL_VERSION == 2660
#include "mc/world/level/BlockDestroySound.h"
#include "mc/world/level/block/components/BlockComponentDirectData.h"
#ifdef BR_CLIENT
#include "mc/util/NamedMolangScript.h"
#include "mc/world/actor/ActorDefinitionDescriptor.h"
#endif
#elif BR_LL_VERSION != 2651
#error Unsupported Bearing LeviLamina line
#endif

namespace br::game {

bool destroyBlock(Level& level, BlockSource& region, BlockPos const& pos, bool drops, BlockChangeContext const& ctx) {
#if BR_LL_VERSION >= 2660
    return level.destroyBlock(region, pos, drops, ctx, BlockDestroySound::Play);
#else
    return level.destroyBlock(region, pos, drops, ctx);
#endif
}

void updateNeighborsAt(BlockSource& region, BlockPos const& pos) {
#if BR_LL_VERSION >= 2660
    // After a contraption or clone finishes its batch, notify the six adjacent blocks.
    // The 26.60 overload requires a NeighborChangeHistory that mods cannot construct.
    static constexpr int offsets[][3] = {{-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}};
    for (auto const& [dx, dy, dz] : offsets) {
        BlockPos const next{pos.x + dx, pos.y + dy, pos.z + dz};
        if (next.y < region.getMinHeight() || next.y >= region.getMaxHeight()) continue;
        region.getBlock(next).neighborChanged(region, next, pos);
    }
#else
    region.updateNeighborsAt(pos);
#endif
}

float destroySpeed(Block const& block) {
#if BR_LL_VERSION >= 2660
    return block.mDirectData->mDestroySpeed;
#else
    return block.getBlockType().getDestroySpeed();
#endif
}

bool canPlaceIn(BlockSource& region, AABB const& box) {
#if BR_LL_VERSION >= 2660
    // getEntities tests the actors' actual bounding boxes; drops don't block placement.
    for (auto* actor : region.getEntities(box)) {
        if (actor && !actor->mRemoved && actor->mBlocksBuilding) return false;
    }
    return true;
#else
    return region.isUnobstructedByEntities(box, nullptr);
#endif
}

bool itemHasTag(ItemStack const& stack, ItemTag const& tag) {
#if BR_LL_VERSION >= 2660
    return stack.mItem && stack.mItem->hasTag(tag);
#else
    return stack.hasTag(tag);
#endif
}

bool itemHasTag(ItemStack const& stack, ToolTag tag) {
#if BR_LL_VERSION >= 2660
    static ItemTag const tags[] = {
        ItemTag{HashedString("minecraft:is_axe")},
        ItemTag{HashedString("minecraft:iron_tier")},
        ItemTag{HashedString("minecraft:copper_tier")},
        ItemTag{HashedString("minecraft:stone_tier")},
        ItemTag{HashedString("minecraft:netherite_tier")},
        ItemTag{HashedString("minecraft:diamond_tier")},
    };
    return itemHasTag(stack, tags[static_cast<unsigned>(tag)]);
#else
    switch (tag) {
    case ToolTag::Hatchet: return itemHasTag(stack, VanillaItemTags::Hatchet());
    case ToolTag::IronTier: return itemHasTag(stack, VanillaItemTags::IronTier());
    case ToolTag::CopperTier: return itemHasTag(stack, VanillaItemTags::CopperTier());
    case ToolTag::StoneTier: return itemHasTag(stack, VanillaItemTags::StoneTier());
    case ToolTag::NetheriteTier: return itemHasTag(stack, VanillaItemTags::NetheriteTier());
    case ToolTag::DiamondTier: return itemHasTag(stack, VanillaItemTags::DiamondTier());
    }
    return false;
#endif
}

float furnaceFuelTicks(ItemStack const& stack) {
#if BR_LL_VERSION >= 2660
    auto const* item = stack.mItem.get();
    return item ? FurnaceBlockActor::getItemBurnDuration(*item, 200.f) : 0.f;
#else
    return FurnaceBlockActor::getBurnDuration(stack, 200.f);
#endif
}

bool matchesIngredient(Recipe const& recipe, ItemDescriptor const& ingredient, ItemStack const& stack) {
#if BR_LL_VERSION >= 2660
    // Automated crafting has no player or crafting screen.
    return recipe.itemValidForRecipe(ingredient, stack, nullptr);
#else
    return recipe.itemValidForRecipe(ingredient, stack);
#endif
}

void executeActorEvent(Actor& actor, std::string const& event, VariantParameterList const& params) {
#if BR_LL_VERSION >= 2660 && defined(BR_CLIENT)
    // Actor::executeEvent is not exported on this client.
    ActorDefinitionDescriptor::executeEvent(actor, event, params);
#else
    actor.executeEvent(event, params);
#endif
}

} // namespace br::game
