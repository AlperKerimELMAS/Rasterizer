#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <vector>
#include <cmath>
#include "output.h"
#include "scene.h"

void gammaCorrection(std::vector<RGB> &colors)
{
    // 1 / gamma = 0.45454545454
    double gCorrectCoeff = 0.45454545454;
    for (RGB &color : colors)
    {
        color.red = std::round(std::pow(std::clamp(color.red, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
        color.green = std::round(std::pow(std::clamp(color.green, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
        color.blue = std::round(std::pow(std::clamp(color.blue, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
    }
}

void valueCorrection(std::vector<RGB> &colors)
{
    for (RGB &color : colors)
    {
        color.red = std::round(std::clamp(color.red, 0.0, 255.0));
        color.green = std::round(std::clamp(color.green, 0.0, 255.0));
        color.blue = std::round(std::clamp(color.blue, 0.0, 255.0));
    }
}

// Left bottom pixel is (0,0)
void output(const std::vector<RGB> &colors, const std::string &imageName, int horRes, int verRes)
{
    std::ofstream out(imageName);
    if (!out)
    {
        std::cerr << "PPM file could not be created / overriden.\n";
        return;
    }

    out << "P3\n";
    out << "# " << imageName << '\n';
    out << horRes << ' ' << verRes << '\n';
    out << "255" << '\n';

    int row = verRes - 1;
    int column = 0;
    int total = verRes * horRes;
    for (int i = 0; i < total; i++)
    {
        const RGB &color = colors[row * horRes + column];
        out << static_cast<int>(color.red) << ' ';
        out << static_cast<int>(color.green) << ' ';
        out << static_cast<int>(color.blue) << ' ';

        column++;
        if (column == horRes)
        {
            out << '\n';
            row--;
            column = 0;
        }
    }
}