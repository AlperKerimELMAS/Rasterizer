#ifndef TRANSFORM_H
#define TRANSFORM_H
#include <array>
#include "scene.h"

typedef std::array<std::array<double, 4>, 4> Matrix4;
inline constexpr double pi = 3.14159265358979323846;
inline constexpr Matrix4 identityMatrix = {{{1, 0, 0, 0},
                                            {0, 1, 0, 0},
                                            {0, 0, 1, 0},
                                            {0, 0, 0, 1}}};

VecPt vertex2pt(const Vertex &vec);
Matrix4 getTranspose(const Matrix4 &m);
Matrix4 multiplyMatrix(const Matrix4 &m1, const Matrix4 &m2);
VecPt multiplyMatrixVecPt(const Matrix4 &tf, const VecPt &vp);
Matrix4 getTranslationM4(const Translation &tr);
Matrix4 getTranslationM4(double tx, double ty, double tz);
Matrix4 getScalingM4(const Scaling &sc);
Matrix4 getScalingM4(double sx, double sy, double sz);
Matrix4 getXRotationM4(const Rotation &rt);
Matrix4 getXRotationM4(double angle);
Matrix4 getYRotationM4(const Rotation &rt);
Matrix4 getYRotationM4(double angle);
Matrix4 getZRotationM4(const Rotation &rt);
Matrix4 getZRotationM4(double angle);
Matrix4 getArbitraryRotation(const Rotation &rt);
Matrix4 getArbitraryRotation(double angle, const Param3D &axis);
Matrix4 getCameraTfM4(const Camera &cam);
Matrix4 getOrth2CvvM4(const Camera &cam);
Matrix4 getP2CvvM4(const Camera &cam);
void perspectiveDivide(VecPt &vp);
PixelVP cvvToViewport(const Camera &cam, const VecPt &vp);

#endif