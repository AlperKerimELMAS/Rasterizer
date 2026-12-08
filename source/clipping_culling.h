#ifndef CLIPPING_CULLING_H
#define CLIPPING_CULLING_H
#include "scene.h"
#include "transform.h"

bool backfaceCull(ProjectionType projType, const VecPt &v0, const VecPt &v1, const VecPt &v2);
bool frustumCull(const VecPt &v0, const VecPt &v1, const VecPt &v2);

#endif