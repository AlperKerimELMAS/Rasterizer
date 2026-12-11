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

void rasterizeLineXHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMPLINGcoeff)
{
    if (SUPERSAMPLING_ON)
    {
        int belowOffset = -1;
        int aboveOffset = 1;
        for (int i = 1; i <= SUPERSAMPLINGcoeff - 1; i++)
        {
            int direction = (i % 2 == 0) ? aboveOffset++ : belowOffset--;
            PixelVP temp1{p0.color, p0.x, p0.y + direction, p0.depth};
            PixelVP temp2{p1.color, p1.x, p1.y + direction, p1.depth};
            rasterizeLineXHelper(buffer, temp1, temp2, horRes, verRes, false, 1);
        }
    }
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

void rasterizeLineYHelper(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMPLINGcoeff)
{
    if (SUPERSAMPLING_ON)
    {
        int leftOffset = -1;
        int rightOffset = 1;
        for (int i = 1; i <= SUPERSAMPLINGcoeff - 1; i++)
        {
            int direction = (i % 2 == 0) ? rightOffset++ : leftOffset--;
            PixelVP temp1{p0.color, p0.x + direction, p0.y, p0.depth};
            PixelVP temp2{p1.color, p1.x + direction, p1.y, p1.depth};
            rasterizeLineYHelper(buffer, temp1, temp2, horRes, verRes, false, 1);
        }
    }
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
        else // choose N
            d += 2 * step * (x1 - x0);
        color = rgbAdd(color, dColor);
        depth += ddepth;
    }
}

void rasterizeLine(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, int horRes, int verRes, bool SUPERSAMPLING_ON, int SUPERSAMPLINGcoeff)
{
    int x0 = std::round(p0.x);
    int y0 = std::round(p0.y);
    int x1 = std::round(p1.x);
    int y1 = std::round(p1.y);

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    if (dy <= dx)
    { // <= 45 degrees, walk through X
        if (x0 <= x1)
            rasterizeLineXHelper(buffer, p0, p1, horRes, verRes, SUPERSAMPLING_ON, SUPERSAMPLINGcoeff);
        else
            rasterizeLineXHelper(buffer, p1, p0, horRes, verRes, SUPERSAMPLING_ON, SUPERSAMPLINGcoeff);
    }
    else
    { // > 45 degrees, walk thorugh Y
        if (y0 <= y1)
            rasterizeLineYHelper(buffer, p0, p1, horRes, verRes, SUPERSAMPLING_ON, SUPERSAMPLINGcoeff);
        else
            rasterizeLineYHelper(buffer, p1, p0, horRes, verRes, SUPERSAMPLING_ON, SUPERSAMPLINGcoeff);
    }
}

void rasterizeTriangle(std::vector<DepthBuffer> &buffer, const PixelVP &p0, const PixelVP &p1, const PixelVP &p2, int horRes, int verRes)
{
    int x0 = std::round(p0.x);
    int y0 = std::round(p0.y);
    int x1 = std::round(p1.x);
    int y1 = std::round(p1.y);
    int x2 = std::round(p2.x);
    int y2 = std::round(p2.y);

    // Bounding box
    int xMin = std::min({x0, x1, x2});
    int xMax = std::max({x0, x1, x2});
    int yMin = std::min({y0, y1, y2});
    int yMax = std::max({y0, y1, y2});

    // f12 = f20 = f01 for vertices, all are base * relative height
    double denum = x0 * (y1 - y2) + y0 * (x2 - x1) + x1 * y2 - y1 * x2;
    if (denum <= 1e-10 && denum >= -1e-10)
        return;

    // Incremental method is preferred for efficiency
    double alpha = (xMin * (y1 - y2) + yMin * (x2 - x1) + x1 * y2 - y1 * x2) / denum;
    double beta = (xMin * (y2 - y0) + yMin * (x0 - x2) + x2 * y0 - y2 * x0) / denum;
    double alphaPrev = alpha; // Previous row's first column's alpha
    double betaPrev = beta;   // Previous row's first column's beta
    double d_alphaX = (y1 - y2) / denum;
    double d_betaX = (y2 - y0) / denum;
    double d_alphaY = (x2 - x1) / denum;
    double d_betaY = (x0 - x2) / denum;
    // gamma = 1 - (alpha + beta)

    for (int y = yMin; y <= yMax; y++)
    {
        for (int x = xMin; x <= xMax; x++)
        {
            if (alpha >= -1e-10 && beta >= -1e-10 && (alpha + beta) <= (1 + 1e-10))
            {
                RGB color = rgbAdd(rgbScale(p0.color, alpha), rgbAdd(rgbScale(p1.color, beta), rgbScale(p2.color, (1 - alpha - beta))));
                double depth = p0.depth * alpha + p1.depth * beta + p2.depth * (1 - alpha - beta);
                updateBuffer(buffer, x, y, color, depth, horRes, verRes);
            }
            alpha += d_alphaX;
            beta += d_betaX;
        }
        alpha = alphaPrev + d_alphaY;
        beta = betaPrev + d_betaY;
        alphaPrev = alpha;
        betaPrev = beta;
    }
}