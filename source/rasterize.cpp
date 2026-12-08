#include "rasterize.h"
#include <vector>
#include <cmath>
#include "scene.h"

void updateBuffer(std::vector<DepthBuffer> &buffer, int x, int y, const RGB &color, double depth, int horRes, int verRes)
{
    int index = y * horRes + x;
    if (x >= horRes || x < 0 || y >= verRes || y < 0)
        return;

    if (depth <= buffer[index].depth)
    {
        buffer[index].depth = depth;
        buffer[index].color = color;
    }
}

void rasterizeLineXHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes)
{
    // Rounding x and y values
    int x0 = std::round(p0.x);
    int y0 = std::round(p0.y);
    int x1 = std::round(p1.x);
    int y1 = std::round(p1.y);

    int step = (y1 >= y0) ? 1 : -1;

    int y = y0;
    int d = 2 * step * (y0 - y1) + (x1 - x0);
    RGB color = p0.color;
    RGB dColor = rgbScale(rgbSubtract(p1.color, p0.color), (1.0 / (x1 - x0)));
    double depth = p0.depth;
    double ddepth = (p1.depth - p0.depth) / (x1 - x0);
    for (int x = x0; x <= x1; x++)
    {
        updateBuffer(buffer, x, y, color, depth, horRes, verRes);
        if (d < 0)
        { // choose NE
            y += step;
            d += 2 * (step * (y0 - y1) + (x1 - x0));
        }
        else // choose E
            d += 2 * step * (y0 - y1);
        color = rgbAdd(color, dColor);
        depth += ddepth;
    }
}

void rasterizeLineYHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes)
{
    // Rounding x and y values
    int x0 = std::round(p0.x);
    int y0 = std::round(p0.y);
    int x1 = std::round(p1.x);
    int y1 = std::round(p1.y);

    int step = (x1 >= x0) ? 1 : -1;

    int x = x0;
    int d = (y0 - y1) + 2 * step * (x1 - x0);
    RGB color = p0.color;
    RGB dColor = rgbScale(rgbSubtract(p1.color, p0.color), (1.0 / (y1 - y0)));
    double depth = p0.depth;
    double ddepth = (p1.depth - p0.depth) / (y1 - y0);
    for (int y = y0; y <= y1; y++)
    {
        updateBuffer(buffer, x, y, color, depth, horRes, verRes);
        if (d > 0)
        { // choose NE
            x += step;
            d += 2 * ((y0 - y1) + step * (x1 - x0));
        }
        else // choose E
            d += 2 * step * (x1 - x0);
        color = rgbAdd(color, dColor);
        depth += ddepth;
    }
}

void rasterizeLine(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes)
{
    // Rounding x and y values
    int x0 = std::round(p0.x);
    int y0 = std::round(p0.y);
    int x1 = std::round(p1.x);
    int y1 = std::round(p1.y);

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    if (dy <= dx)
    { // <= 45 degrees, walk through X
        if (x0 <= x1)
            rasterizeLineXHelper(buffer, p0, p1, horRes, verRes);
        else
            rasterizeLineXHelper(buffer, p1, p0, horRes, verRes);
    }
    else
    { // > 45 degrees, walk thorugh Y
        if (y0 <= y1)
            rasterizeLineYHelper(buffer, p0, p1, horRes, verRes);
        else
            rasterizeLineYHelper(buffer, p1, p0, horRes, verRes);
    }
}