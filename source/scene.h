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
    RGB color;
    double x;
    double y;
    double depth;
};

struct DepthBuffer
{
    RGB color;
    double depth;
};

struct Vertex
{
    Param3D pos;
    RGB color;
    int id;
};

struct ClipVertex
{
    VecPt pos;
    RGB color;
};

struct Translation
{
    Param3D t;
    int id;
};

struct Scaling
{
    Param3D s;
    int id;
};

struct Rotation
{
    Param3D axis;
    double angle;
    int id;
};

struct Triangle
{
    int v1;
    int v2;
    int v3;
};

struct Mesh
{
    std::vector<Triangle> triangles;
    int id;
};

struct Transformation
{
    int id;
    TransformationType type;
};

struct Instance
{
    std::vector<Transformation> transformations;
    int id;
    int meshID;
    InstanceType type;
};

struct Camera
{
    Param3D pos;
    Param3D gaze;
    Param3D u;
    Param3D v;
    Param3D w;
    ProjectionType projectType;
    std::string outName{};
    int id;
    double left;
    double right;
    double top;
    double bottom;
    double near;
    double far;
    int horRes;
    int verRes;
};

struct Scene
{
    std::vector<Camera> cameras;
    std::vector<Vertex> vertices;
    std::vector<Translation> translations;
    std::vector<Scaling> scalings;
    std::vector<Rotation> rotations;
    std::vector<Mesh> meshes;
    std::vector<Instance> instances;
    RGB bgColor;
    bool cullingEnabled;
};

RGB rgbAdd(const RGB &r1, const RGB &r2);
RGB rgbSubtract(const RGB &r1, const RGB &r2);
RGB rgbScale(const RGB &r, double x);
Param3D scaleParam(const Param3D &p, double x);
double dotProduct(const Param3D &m1, const Param3D &m2);
Param3D crossProduct(const Param3D &m1, const Param3D &m2);
Param3D subtractParam(const Param3D &pt1, const Param3D &pt2);
DepthBuffer bufferAdd(const DepthBuffer &d1, const DepthBuffer &d2);
DepthBuffer bufferScale(const DepthBuffer &d, double s);
void normalize(Param3D &vec);

#endif