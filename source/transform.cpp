#include "transform.h"
#include "scene.h"
#include <array>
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

Param3D subtract3D(const Param3D &pt1, const Param3D &pt2)
{
    return Param3D{pt1.x - pt2.x, pt1.y - pt2.y, pt1.z - pt2.z};
}

void normalize(Param3D &vec)
{
    double length = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    double sqLength = std::sqrt(length);

    if(sqLength == 0)
        return;
        
    vec.x /= sqLength;
    vec.y /= sqLength;
    vec.z /= sqLength;
}

Matrix4 getTranspose(const Matrix4 &m)
{
    Matrix4 result{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            result[j][i] = m[i][j];
    return result;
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

Matrix4 getTranslationM4(double tx, double ty, double tz)
{
    return Matrix4{{{1, 0, 0, tx},
                    {0, 1, 0, ty},
                    {0, 0, 1, tz},
                    {0, 0, 0, 1}}};
}

Matrix4 getTranslationM4(const Translation &tr)
{
    return getTranslationM4(tr.t.x, tr.t.y, tr.t.z);
}

Matrix4 getScalingM4(double sx, double sy, double sz)
{
    return Matrix4{{{sx, 0, 0, 0},
                    {0, sy, 0, 0},
                    {0, 0, sz, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getScalingM4(const Scaling &sc)
{
    return getScalingM4(sc.s.x, sc.s.y, sc.s.z);
}

Matrix4 getXRotationM4(double angle)
{
    double rad = angle * (pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{1, 0, 0, 0},
                    {0, cosA, -sinA, 0},
                    {0, sinA, cosA, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getXRotationM4(const Rotation &rt)
{
    return getXRotationM4(rt.angle);
}

Matrix4 getYRotationM4(double angle)
{
    double rad = angle * (pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{cosA, 0, sinA, 0},
                    {0, 1, 0, 0},
                    {-sinA, 0, cosA, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getYRotationM4(const Rotation &rt)
{
    return getYRotationM4(rt.angle);
}

Matrix4 getZRotationM4(double angle)
{
    double rad = angle * (pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    return Matrix4{{{cosA, -sinA, 0, 0},
                    {sinA, cosA, 0, 0},
                    {0, 0, 1, 0},
                    {0, 0, 0, 1}}};
}

Matrix4 getZRotationM4(const Rotation &rt)
{
    return getZRotationM4(rt.angle);
}

Matrix4 getArbitraryRotation(double angle, const Param3D &axis)
{
    Param3D u = axis;
    normalize(u);
    double absUx = std::abs(u.x);
    double absUy = std::abs(u.y);
    double absUz = std::abs(u.z);
    int minIndex = (absUx <= absUy && absUx <= absUz) ? 0 : ((absUy <= absUz) ? 1 : 2);

    Param3D v;
    switch (minIndex)
    {
    case 0:
        v.x = 0;
        v.y = -u.z;
        v.z = u.y;
        break;
    case 1:
        v.y = 0;
        v.x = -u.z;
        v.z = u.x;
        break;
    case 2:
        v.z = 0;
        v.x = -u.y;
        v.y = u.x;
        break;
    }
    normalize(v);
    Param3D w = crossProduct(u, v);

    Matrix4 m{{{u.x, u.y, u.z, 0},
               {v.x, v.y, v.z, 0},
               {w.x, w.y, w.z, 0},
               {0, 0, 0, 1}}};
    Matrix4 mInv = getTranspose(m);
    return multiplyMatrix(mInv, multiplyMatrix(getXRotationM4(angle), m));
}

Matrix4 getArbitraryRotation(const Rotation &rt)
{
    return getArbitraryRotation(rt.angle, rt.axis);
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
