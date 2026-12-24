#pragma once

#include <string>

class AABB;
class Actor;
class Block;
class BlockChangeContext;
class BlockPos;
class BlockSource;
class ItemDescriptor;
class ItemStack;
class Level;
class Recipe;
struct ItemTag;
struct VariantParameterList;

namespace br::game {

bool destroyBlock(Level& level, BlockSource& region, BlockPos const& pos, bool drops, BlockChangeContext const& ctx);
void updateNeighborsAt(BlockSource& region, BlockPos const& pos);
[[nodiscard]] float destroySpeed(Block const& block);
[[nodiscard]] bool  canPlaceIn(BlockSource& region, AABB const& box);
[[nodiscard]] bool  itemHasTag(ItemStack const& stack, ItemTag const& tag);
enum class ToolTag { Hatchet, IronTier, CopperTier, StoneTier, NetheriteTier, DiamondTier };
[[nodiscard]] bool  itemHasTag(ItemStack const& stack, ToolTag tag);
[[nodiscard]] float furnaceFuelTicks(ItemStack const& stack);
[[nodiscard]] bool  matchesIngredient(Recipe const& recipe, ItemDescriptor const& ingredient, ItemStack const& stack);
void executeActorEvent(Actor& actor, std::string const& event, VariantParameterList const& params);

} // namespace br::game
