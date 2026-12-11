#include "scene.h"
#include <cmath>

double dotProduct(const Param3D &m1, const Param3D &m2)
{
    return (m1.x * m2.x + m1.y * m2.y + m1.z * m2.z);
}

Param3D crossProduct(const Param3D &m1, const Param3D &m2)
{
    return Param3D{
        (m1.y * m2.z - m1.z * m2.y),
        (m1.z * m2.x - m1.x * m2.z),
        (m1.x * m2.y - m1.y * m2.x)};
}

Param3D subtractParam(const Param3D &p1, const Param3D &p2)
{
    return Param3D{p1.x - p2.x, p1.y - p2.y, p1.z - p2.z};
}

Param3D scaleParam(const Param3D &p, double s)
{
    return Param3D{p.x * s, p.y * s, p.z * s};
}

void normalize(Param3D &vec)
{
    double sqLength = std::sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    if (sqLength == 0)
        return;

    vec.x /= sqLength;
    vec.y /= sqLength;
    vec.z /= sqLength;
}

RGB rgbAdd(const RGB &r1, const RGB &r2)
{
    return RGB{r1.red + r2.red, r1.green + r2.green, r1.blue + r2.blue};
}

RGB rgbSubtract(const RGB &r1, const RGB &r2)
{
    return RGB{r1.red - r2.red, r1.green - r2.green, r1.blue - r2.blue};
}

RGB rgbScale(const RGB &r, double s)
{
    return RGB{r.red * s, r.green * s, r.blue * s};
}

DepthBuffer bufferAdd(const DepthBuffer &d1, const DepthBuffer &d2)
{
    return DepthBuffer{rgbAdd(d1.color, d2.color), d1.depth + d2.depth};
}

DepthBuffer bufferScale(const DepthBuffer &d, double s)
{
    return DepthBuffer{rgbScale(d.color, s), d.depth * s};
}
