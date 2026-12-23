#ifdef BR_CLIENT

#include "client/render/WorldBlock.h"
#include "ll/api/memory/Hook.h"
#include "mc/world/level/block/Block.h"
#include "mod/Module.h"

#if BR_LL_VERSION >= 2660
#include "mc/client/renderer/block/BlockTessellator.h"
#else
#include "mc/client/renderer/block/tessellation_pipeline/client_block_pipeline/PipelineError.h"
#include "mc/client/renderer/block/tessellation_pipeline/client_block_pipeline/WorldExtractorStep.h"
#endif

namespace br::client::render {
namespace {
std::vector<WorldBlockFilter>& filters() {
    static std::vector<WorldBlockFilter> all;
    return all;
}

Block const* worldModel(Block const& block, BlockPos const& pos) {
    auto const* model = &block;
    for (auto filter : filters()) {
        model = filter(*model, pos);
        if (!model) break;
    }
    return model;
}

#if BR_LL_VERSION >= 2660
// WorldExtractorStep is no longer exported. Use the world pass, not the item
// tessellation path used to draw the Guide's inventory and scene previews.
LL_TYPE_INSTANCE_HOOK(
    WorldBlockHook,
    ll::memory::HookPriority::Normal,
    BlockTessellator,
    &BlockTessellator::tessellateBlockInWorld,
    bool,
    Tessellator& tess,
    Block const& block,
    BlockPos const& pos,
    std::bitset<6> faces,
    AirAndSimpleBlockBits const* bits
) {
    if (!block.getTypeName().starts_with("bearing:")) return origin(tess, block, pos, faces, bits);
    auto const* model = worldModel(block, pos);
    return model && origin(tess, *model, pos, faces, bits);
}
#else
LL_STATIC_HOOK(
    WorldBlockHook,
    ll::memory::HookPriority::Normal,
    &ClientBlockPipeline::WorldExtractorStep::extractCustomBlock,
    std::optional<ClientBlockPipeline::PipelineError>,
    Block const& block,
    ClientBlockPipeline::WorldExtractorStep::BlockIterationData const& iter,
    ClientBlockPipeline::WorldExtractorStep::ExtractionData& extraction,
    ClientBlockPipeline::WorldView::Interface* view,
    bool cull,
    ClientBlockPipeline::VisualReference visual,
    ClientBlockPipeline::ITintResolver& tint,
    BiomeTintCache* cache,
    BlockPos const& min,
    bool ignoreTransforms
) {
    auto const* model = &block;
    if (visual == ClientBlockPipeline::VisualReference::Block) {
        BlockPos const& rel = iter.relativePos;
        model = worldModel(block, {min.x + rel.x, min.y + rel.y, min.z + rel.z});
        if (!model) return std::nullopt;
    }
    return origin(*model, iter, extraction, view, cull, visual, tint, cache, min, ignoreTransforms);
}
#endif

struct WorldBlockModule {
    void install() { WorldBlockHook::hook(); }
    void uninstall() { WorldBlockHook::unhook(); }
};
} // namespace

WorldBlockRegistration::WorldBlockRegistration(WorldBlockFilter filter) { filters().push_back(filter); }
} // namespace br::client::render

BR_REGISTER_MODULE(br::client::render::WorldBlockModule);
#endif
