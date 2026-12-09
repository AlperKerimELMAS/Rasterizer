#include "clipping_culling.h"
#include "scene.h"
#include "transform.h"

// On camera space, after modelling and camera transformation
bool backfaceCull(ProjectionType projType, const VecPt &v0, const VecPt &v1, const VecPt &v2)
{
    Param3D v0_param = {v0.x, v0.y, v0.z};
    Param3D v1_param = {v1.x, v1.y, v1.z};
    Param3D v2_param = {v2.x, v2.y, v2.z};

    Param3D vec01 = subtractParam(v1_param, v0_param);
    Param3D vec02 = subtractParam(v2_param, v0_param);
    Param3D normalTriangle = crossProduct(vec01, vec02);

    if (projType == ProjectionType::PERSPECTIVE)
        return (dotProduct(normalTriangle, v0_param) >= 0);
    else
        return (dotProduct(normalTriangle, Param3D{0, 0, -1}) >= 0);
}

// Before perspective divide, on clipspace, vertices should lie between [-w,w]
bool frustumCull(const VecPt &v0, const VecPt &v1, const VecPt &v2)
{
    bool leftCull = v0.x < -v0.w && v1.x < -v1.w && v2.x < -v2.w;
    bool rightCull = v0.x > v0.w && v1.x > v1.w && v2.x > v2.w;
    bool bottomCull = v0.y < -v0.w && v1.y < -v1.w && v2.y < -v2.w;
    bool topCull = v0.y > v0.w && v1.y > v1.w && v2.y > v2.w;
    bool nearCull = v0.z < -v0.w && v1.z < -v1.w && v2.z < -v2.w;
    bool farCull = v0.z > v0.w && v1.z > v1.w && v2.z > v2.w;

    return leftCull || rightCull || bottomCull || topCull || nearCull || farCull;
}

// Liang-Barsky Line Clipping, for wireframe triangle
bool visible(double den, double num, double &t_e, double &t_l)
{
    // den = x1 - x0, num = xmin - x0 for left edge
    if (den > 0) // potentially entering
    {
        double t = num / den;
        if (t > t_l)
            return false;
        if (t > t_e)
            t_e = t;
    }
    else if (den < 0) // potentially leaving
    {
        double t = num / den;
        if (t < t_e)
            return false;
        if (t < t_l)
            t_l = t;
    }
    else if (num > 0) // den = 0, x0 = x1 and x_min > x0, line parallel to edge
        return false;
    return true;
}

// Before perspective divide, after other transformations
bool clipLine(ClipVertex &v0, ClipVertex &v1)
{
    double t_e = 0;
    double t_l = 1;
    double dx = v1.pos.x - v0.pos.x;
    double dy = v1.pos.y - v0.pos.y;
    double dz = v1.pos.z - v0.pos.z;
    double w0 = v0.pos.w;
    double w1 = v1.pos.w;
    double dw = w1 - w0;

    // den = dw + dx, num = -w0 - x0 for left edge
    if (visible(dw + dx, -w0 - v0.pos.x, t_e, t_l) &&
        visible(dw - dx, v0.pos.x - w0, t_e, t_l) &&
        visible(dw + dy, -w0 - v0.pos.y, t_e, t_l) &&
        visible(dw - dy, v0.pos.y - w0, t_e, t_l) &&
        visible(dw + dz, -w0 - v0.pos.z, t_e, t_l) &&
        visible(dw - dz, v0.pos.z - w0, t_e, t_l))
    {
        RGB dc = rgbSubtract(v1.color, v0.color);
        if (t_l < 1)
        {
            v1.pos.x = v0.pos.x + (dx * t_l);
            v1.pos.y = v0.pos.y + (dy * t_l);
            v1.pos.z = v0.pos.z + (dz * t_l);
            v1.pos.w = v0.pos.w + (dw * t_l);
            v1.color = rgbAdd(v0.color, rgbScale(dc, t_l));
        }
        if (t_e > 0)
        {
            v0.pos.x = v0.pos.x + (dx * t_e);
            v0.pos.y = v0.pos.y + (dy * t_e);
            v0.pos.z = v0.pos.z + (dz * t_e);
            v0.pos.w = v0.pos.w + (dw * t_e);
            v0.color = rgbAdd(v0.color, rgbScale(dc, t_e));
        }
        return true;
    }
    return false;
}
