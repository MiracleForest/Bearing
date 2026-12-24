#pragma once

#if BR_LL_VERSION >= 2660
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/SimpleSparseContainer.h"
#include "mc/world/inventory/network/crafting/ItemStackRequestActionCraftHandler.h"
#include "mc/world/item/ItemInstance.h"

namespace br::game {

// 26.60 exposes the consume step, after the server has populated the results but
// before the ingredients are removed. Preserve the server's counts and net IDs.
inline std::vector<ItemInstance> pendingResults(ItemStackRequestActionCraftHandler const& handler) {
    std::vector<ItemInstance> results;
    for (auto const& entry : *handler.mCraftResults) results.push_back(entry.first);
    return results;
}

inline void updateResults(ItemStackRequestActionCraftHandler& handler, std::vector<ItemInstance> const& results) {
    auto& pending = *handler.mCraftResults;
    for (std::size_t i = 0; i < results.size() && i < pending.size(); ++i) {
        if (!results[i].mUserData) continue;
        pending[i].first.setUserData(results[i].mUserData->clone());
        if (!handler.mCreatedOutputSparseContainer) continue;
        auto& output = *handler.mCreatedOutputSparseContainer;
        auto const& item = output.getItem(static_cast<int>(i));
        if (item.isNull() || item.getTypeName() != results[i].getTypeName()) continue;
        ItemStack updated(item);
        updated.setUserData(results[i].mUserData->clone());
        output.setItem(static_cast<int>(i), updated);
    }
}

} // namespace br::game
#endif
