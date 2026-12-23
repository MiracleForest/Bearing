#pragma once

#include <string>

#include "mc/util/VariantParameterList.h"
#include "mc/world/item/ItemTag.h"

class Actor;
class Block;
class BlockPos;
class BlockSource;
class ItemStack;
class Level;
struct BlockChangeContext;

namespace br::game {

bool destroyBlock(Level& level, BlockSource& region, BlockPos const& pos, bool drops, BlockChangeContext const& ctx);
void updateNeighborsAt(BlockSource& region, BlockPos const& pos);
[[nodiscard]] float destroySpeed(Block const& block);
[[nodiscard]] bool  itemHasTag(ItemStack const& stack, ItemTag const& tag);
void executeActorEvent(Actor& actor, std::string const& event, VariantParameterList const& params);

} // namespace br::game
