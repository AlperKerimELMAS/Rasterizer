#include "transform.h"
#include "scene.h"
#include <array>
#include <cmath>
#include <numbers>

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

// Multplication for 4x4 matrices
Matrix4 multiplyMatrix(const Matrix4 &m1, const Matrix4 &m2)
{
    Matrix4 result{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            result[i][j] = m1[i][0] * m2[0][j] + m1[i][1] * m2[1][j] + m1[i][2] * m2[2][j] + m1[i][3] * m2[3][j];

    return result;
}

// Multiply 4x4 matrix with 4x1 matrix
VecPt multiplyMatrixVecPt(const Matrix4 &tf, const VecPt &vp)
{
    VecPt res{};
    res.x = tf[0][0] * vp.x + tf[0][1] * vp.y + tf[0][2] * vp.z + tf[0][3] * vp.w;
    res.y = tf[1][0] * vp.x + tf[1][1] * vp.y + tf[1][2] * vp.z + tf[1][3] * vp.w;
    res.z = tf[2][0] * vp.x + tf[2][1] * vp.y + tf[2][2] * vp.z + tf[2][3] * vp.w;
    res.w = tf[3][0] * vp.x + tf[3][1] * vp.y + tf[3][2] * vp.z + tf[3][3] * vp.w;
    return res;
}

Matrix4 getTranslationM4(const Translation &tr)
{
    return Matrix4{{{1, 0, 0, tr.t.x},
                    {0, 1, 0, tr.t.y},
                    {0, 0, 1, tr.t.z},
                    {0, 0, 0, 1}}};
}

Matrix4 getScalingM4(const Scaling &sc)
{
    return Matrix4{{{sc.s.x, 0, 0, 0},
                    {0, sc.s.y, 0, 0},
                    {0, 0, sc.s.z, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getXRotationM4(const Rotation &rt)
{
    double rad = rt.angle * (std::numbers::pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{1, 0, 0, 0},
                    {0, cosA, -sinA, 0},
                    {0, sinA, cosA, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getYRotationM4(const Rotation &rt)
{
    double rad = rt.angle * (std::numbers::pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{cosA, 0, sinA, 0},
                    {0, 1, 0, 0},
                    {-sinA, 0, cosA, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getZRotationM4(const Rotation &rt)
{
    double rad = rt.angle * (std::numbers::pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{cosA, -sinA, 0, 0},
                    {sinA, cosA, 0, 0},
                    {0, 0, 1, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getCameraTfM4(const Camera &cam)
{
    return Matrix4{{{cam.u.x, cam.u.y, cam.u.z, -(cam.u.x * cam.pos.x + cam.u.y * cam.pos.y + cam.u.z * cam.pos.z)},
                    {cam.v.x, cam.v.y, cam.v.z, -(cam.v.x * cam.pos.x + cam.v.y * cam.pos.y + cam.v.z * cam.pos.z)},
                    {cam.w.x, cam.w.y, cam.w.z, -(cam.w.x * cam.pos.x + cam.w.y * cam.pos.y + cam.w.z * cam.pos.z)},
                    {0, 0, 0, 1}}};
}

// Orthographic to CVV
Matrix4 getOrth2CvvM4(const Camera &cam)
{
    return Matrix4{{{2 / (cam.right - cam.left), 0, 0, (cam.right + cam.left) / (cam.left - cam.right)},
                    {0, 2 / (cam.top - cam.bottom), 0, (cam.top + cam.bottom) / (cam.bottom - cam.top)},
                    {0, 0, 2 / (cam.near - cam.far), (cam.far + cam.near) / (cam.near - cam.far)},
                    {0, 0, 0, 1}}};
}

// Perspective to CVV (M_per = M_orth * M_p2o)
Matrix4 getP2CvvM4(const Camera &cam)
{
    return Matrix4{{{(2 * cam.near) / (cam.right - cam.left), 0, (cam.right + cam.left) / (cam.right - cam.left), 0},
                    {0, (2 * cam.near) / (cam.top - cam.bottom), (cam.top + cam.bottom) / (cam.top - cam.bottom), 0},
                    {0, 0, (cam.far + cam.near) / (cam.near - cam.far), (-2 * cam.far * cam.near) / (cam.far - cam.near)},
                    {0, 0, -1, 0}}};
}

void perspectiveDivide(VecPt &pt)
{
    if (pt.w == 0)
        return;

    pt.x /= pt.w;
    pt.y /= pt.w;
    pt.z /= pt.w;
    pt.w = 1;
}

PixelVP cvvToViewport(const Camera &cam, const VecPt &vp)
{
    PixelVP res;
    res.x = vp.x * cam.horRes / 2.0 + (cam.horRes - 1) / 2.0;
    res.y = vp.y * cam.verRes / 2.0 + (cam.verRes - 1) / 2.0;
    res.depth = vp.z * 0.5 + 0.5;
    return res;
}
