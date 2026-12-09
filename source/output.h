#ifndef OUTPUT_H
#define OUTPUT_H
#include <vector>
#include <string>
#include "scene.h"

void gammaCorrection(std::vector<DepthBuffer> &buffer);
void valueCorrection(std::vector<DepthBuffer> &buffer);
void output(const std::vector<DepthBuffer> &buffer, const std::string &imageName, int horRes, int verRes);

#endif