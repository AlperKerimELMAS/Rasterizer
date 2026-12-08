#ifndef SCENE_H
#define SCENE_H

#include <string>
#include <vector>

enum class ProjectionType
{
    PERSPECTIVE,
    ORTHOGRAPHIC
};

enum class InstanceType
{
    WIREFRAME,
    SOLID
};

enum class TransformationType
{
    TRANSLATION,
    SCALING,
    ROTATION
};

struct RGB
{
    double red;
    double green;
    double blue;
};

struct Param3D
{
    double x;
    double y;
    double z;
};

struct VecPt
{
    double x;
    double y;
    double z;
    double w;
};

struct PixelVP
{
    double x;
    double y;
    double depth;
    RGB color;
};

struct DepthBuffer
{
    RGB color;
    double depth;
};

struct Vertex
{
    int id;
    Param3D pos;
    RGB color;
};

struct ClipVertex
{
    VecPt pos;
    RGB color;
};

struct Translation
{
    int id;
    Param3D t;
};

struct Scaling
{
    int id;
    Param3D s;
};

struct Rotation
{
    int id;
    double angle;
    Param3D axis;
};

struct Triangle
{
    int v1;
    int v2;
    int v3;
};

struct Mesh
{
    int id;
    std::vector<Triangle> triangles;
};

struct Transformation
{
    int id;
    TransformationType type;
};

struct Instance
{
    int id;
    int meshID;
    InstanceType type;
    std::vector<Transformation> transformations;
};

struct Camera
{
    int id;
    ProjectionType projectType;
    Param3D pos;
    Param3D gaze;
    Param3D u;
    Param3D v;
    Param3D w;
    double left;
    double right;
    double top;
    double bottom;
    double near;
    double far;
    int horRes;
    int verRes;
    std::string outName{};
};

struct Scene
{
    RGB bgColor;
    bool cullingEnabled;
    std::vector<Camera> cameras;
    std::vector<Vertex> vertices;
    std::vector<Translation> translations;
    std::vector<Scaling> scalings;
    std::vector<Rotation> rotations;
    std::vector<Mesh> meshes;
    std::vector<Instance> instances;
};

RGB rgbAdd(const RGB &r1, const RGB &r2);
RGB rgbSubtract(const RGB &r1, const RGB &r2);
RGB rgbScale(const RGB &r, double x);
Param3D scaleParam(const Param3D &p, double x);
double dotProduct(const Param3D &m1, const Param3D &m2);
Param3D crossProduct(const Param3D &m1, const Param3D &m2);
Param3D subtract3D(const Param3D &pt1, const Param3D &pt2);
void normalize(Param3D &vec);

#endif