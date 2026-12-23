#pragma once

#include "mc/client/renderer/Tessellator.h"
#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"

namespace br::client::render {

inline void texturedQuad(
    Tessellator& tess,
    Vec3 const& p0, Vec2 const& uv0,
    Vec3 const& p1, Vec2 const& uv1,
    Vec3 const& p2, Vec2 const& uv2,
    Vec3 const& p3, Vec2 const& uv3
) {
#if BR_LL_VERSION >= 2660
    // simpleQuad is no longer exported. Feed UV0 before each vertex of the QuadList.
    auto emit = [&](Vec3 const& p, Vec2 const& uv) {
        tess.mNextUV[0].get() = glm::vec2{uv.x, uv.y};
        tess.vertex(p.x, p.y, p.z);
    };
    emit(p0, uv0);
    emit(p1, uv1);
    emit(p2, uv2);
    emit(p3, uv3);
#else
    tess.simpleQuad(p0, uv0, p1, uv1, p2, uv2, p3, uv3);
#endif
}

} // namespace br::client::render
