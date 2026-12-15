#pragma once

#include "geometry/MeshData.h"

namespace maze {

    MeshData makeCube(float size = 1.0f);

    /// A quad covering the whole screen, with positions already in NDC (-1..1) at z = 0.
    /// Counter-clockwise as seen on screen, so back-face culling keeps it.
    MeshData makeScreenQuad();

} // namespace