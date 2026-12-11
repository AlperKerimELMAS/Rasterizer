#ifndef RASTERIZE_H
#define RASTERIZE_H
#include <vector>
#include "scene.h"

void updateBuffer(std::vector<DepthBuffer> &buffer, int x, int y, const RGB &color, double depth, int horRes, int verRes);
void rasterizeLineXHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMPLINGcoeff);
void rasterizeLineYHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMLINGcoeff);
void rasterizeLine(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMPLINGcoeff);
void rasterizeTriangle(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, const PixelVP &p2, int horRes, int verRes);

#endif