#pragma once

class Block;
class BlockPos;

namespace br::client::render {

// Registered once at load time. Called on chunk workers; return the original
// block, a replacement permutation, or nullptr for a fully dynamic model.
using WorldBlockFilter = Block const* (*)(Block const&, BlockPos const&);
struct WorldBlockRegistration {
    explicit WorldBlockRegistration(WorldBlockFilter filter);
};

} // namespace br::client::render
