#ifndef TRANSFORM_H
#define TRANSFORM_H
#include <array>

typedef std::array<std::array<double, 4>, 4> Matrix4;

double dotProduct(const Param3D &, const Param3D &);
Param3D crossProduct(const Param3D &, const Param3D &);
Matrix4 multiplyMatrix(const Matrix4 &, const Matrix4 &);
VecPt multiplyMatrixVecPt(const Matrix4 &, const VecPt &);
Matrix4 getTranslationM4(const Translation &);
Matrix4 getScalingM4(const Scaling &);
Matrix4 getXRotationM4(const Rotation &);
Matrix4 getYRotationM4(const Rotation &);
Matrix4 getZRotationM4(const Rotation &);
Matrix4 getCameraTfM4(const Camera &);
Matrix4 getOrth2CvvM4(const Camera &);
Matrix4 getP2CvvM4(const Camera &);
void perspectiveDivide(VecPt &);
PixelVP cvvToViewport(const Camera &, const VecPt &);

#endif