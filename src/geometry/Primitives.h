#pragma once

#include "geometry/MeshData.h"

namespace maze {

    MeshData makeCube(float size = 1.0f);

    /// A 2 x 2 square centred on the origin in the XY plane (z = 0), counter-clockwise seen
    /// from +Z. Untransformed, its corners are the corners of the screen in NDC (the fade);
    /// scaled and moved, it is any rectangle (the minimap's background and exit).
    MeshData makeQuad();

    /// A flat triangle in the XY plane pointing along +x, 1 unit long, centred on the origin.
    /// The player on the minimap: rotated by the yaw, it points where the camera looks.
    MeshData makeArrow();

} // namespace