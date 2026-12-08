#include "scene.h"

RGB rgbAdd(const RGB &r1, const RGB &r2)
{
    return RGB{r1.red + r2.red, r1.green + r2.green, r1.blue + r2.blue};
}

RGB rgbSubtract(const RGB &r1, const RGB &r2)
{
    return RGB{r1.red - r2.red, r1.green - r2.green, r1.blue - r2.blue};
}

RGB rgbScale(const RGB &r, double x)
{
    return RGB{r.red * x, r.green * x, r.blue * x};
}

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

Param3D subtract3D(const Param3D &pt1, const Param3D &pt2)
{
    return Param3D{pt1.x - pt2.x, pt1.y - pt2.y, pt1.z - pt2.z};
}

Param3D scaleParam(const Param3D &p, double x)
{
    return Param3D{p.x * x, p.y * x, p.z * x};
}

void normalize(Param3D &vec)
{
    double length = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    double sqLength = std::sqrt(length);

    if (sqLength == 0)
        return;

    vec.x /= sqLength;
    vec.y /= sqLength;
    vec.z /= sqLength;
}