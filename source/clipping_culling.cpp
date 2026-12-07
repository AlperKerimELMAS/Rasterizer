#include "clipping_culling.h"
#include "scene.h"
#include "transform.h"

bool backfaceCull(const Camera &cam, const Param3D &v0, const Param3D &v1, const Param3D &v2)
{
    Param3D vec01 = subtract3D(v1, v0);
    Param3D vec02 = subtract3D(v2, v0);
    Param3D normalTriangle = crossProduct(vec01, vec02);
    Param3D cam2triangle = subtract3D(cam.pos, v0);

    return (dotProduct(normalTriangle, cam2triangle) >= 0);
}

