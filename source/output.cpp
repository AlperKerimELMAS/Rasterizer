#include "output.h"
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <vector>
#include <cmath>
#include "scene.h"

void gammaCorrection(std::vector<DepthBuffer> &buffer)
{
    // 1 / gamma = 0.45454545454
    double gCorrectCoeff = 0.45454545454;
    for (DepthBuffer &bf : buffer)
    {
        bf.color.red = std::round(std::pow(std::clamp(bf.color.red, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
        bf.color.green = std::round(std::pow(std::clamp(bf.color.green, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
        bf.color.blue = std::round(std::pow(std::clamp(bf.color.blue, 0.0, 255.0) / 255.0, gCorrectCoeff) * 255);
    }
}

void valueCorrection(std::vector<DepthBuffer> &buffer)
{
    for (DepthBuffer &bf : buffer)
    {
        bf.color.red = std::round(std::clamp(bf.color.red, 0.0, 255.0));
        bf.color.green = std::round(std::clamp(bf.color.green, 0.0, 255.0));
        bf.color.blue = std::round(std::clamp(bf.color.blue, 0.0, 255.0));
    }
}

// Left bottom pixel is (0,0) - OpenGL convention
void output(const std::vector<DepthBuffer> &buffer, const std::string &imageName, int horRes, int verRes)
{
    std::ofstream out(imageName);
    if (!out)
    {
        std::cerr << "PPM output file could not be created.\n";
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
        const RGB &color = buffer[row * horRes + column].color;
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