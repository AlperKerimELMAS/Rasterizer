#ifndef OUTPUT_H
#define OUTPUT_H
#include <vector>
#include <string>
#include "scene.h"

void gammaCorrection(std::vector<RGB> &colors);
void valueCorrection(std::vector<RGB> &colors);
void output(const std::vector<RGB> &colors, const std::string &imageName, int horRes, int verRes);

#endif