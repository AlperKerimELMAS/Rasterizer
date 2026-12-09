#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include "parser.h"
#include "scene.h"
#include "output.h"
#include "transform.h"
#include "clipping_culling.h"
#include "rasterize.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "ERROR: Use './rasterizer input.json'\n";
        return 1;
    }

    auto startTime = std::chrono::steady_clock::now();
    std::string inputPath = argv[1];
    SceneParser parser(inputPath);
    Scene mainScene = parser.parseScene();

    for (const Camera &cam : mainScene.cameras)
    {
        Matrix4 cameraTf = getCameraTfM4(cam);
        Matrix4 toCVV = (cam.projectType == ProjectionType::ORTHOGRAPHIC) ? getOrth2CvvM4(cam) : getP2CvvM4(cam);

        std::vector<DepthBuffer> buffer(cam.horRes * cam.verRes);
        for (DepthBuffer &node : buffer)
        {
            node.color = mainScene.bgColor;
            node.depth = 1.0;
        }
        for (const Instance &inst : mainScene.instances)
        {
            const std::vector<Triangle> &triangles = mainScene.meshes[inst.meshID - 1].triangles;
            const std::vector<Transformation> &transformations = inst.transformations;
            Matrix4 transform = identityMatrix;

            for (const Transformation &trf : transformations)
            {
                if (trf.type == TransformationType::ROTATION)
                {
                    const Rotation &rt = mainScene.rotations[trf.id - 1];
                    Matrix4 rtMatrix = getArbitraryRotation(rt);
                    transform = multiplyMatrix(rtMatrix, transform);
                }
                else if (trf.type == TransformationType::SCALING)
                {
                    const Scaling &sc = mainScene.scalings[trf.id - 1];
                    Matrix4 scMatrix = getScalingM4(sc);
                    transform = multiplyMatrix(scMatrix, transform);
                }
                else if (trf.type == TransformationType::TRANSLATION)
                {
                    const Translation &tr = mainScene.translations[trf.id - 1];
                    Matrix4 trMatrix = getTranslationM4(tr);
                    transform = multiplyMatrix(trMatrix, transform);
                }
            }
            for (const Triangle &t : triangles)
            {
                const Vertex &v1 = mainScene.vertices[t.v1 - 1];
                const Vertex &v2 = mainScene.vertices[t.v2 - 1];
                const Vertex &v3 = mainScene.vertices[t.v3 - 1];

                VecPt v1Pt = vertex2pt(v1);
                VecPt v2Pt = vertex2pt(v2);
                VecPt v3Pt = vertex2pt(v3);

                // Modelling transformations
                v1Pt = multiplyMatrixVecPt(transform, v1Pt);
                v2Pt = multiplyMatrixVecPt(transform, v2Pt);
                v3Pt = multiplyMatrixVecPt(transform, v3Pt);

                // Camera transformations
                v1Pt = multiplyMatrixVecPt(cameraTf, v1Pt);
                v2Pt = multiplyMatrixVecPt(cameraTf, v2Pt);
                v3Pt = multiplyMatrixVecPt(cameraTf, v3Pt);

                if (mainScene.cullingEnabled && backfaceCull(cam.projectType, v1Pt, v2Pt, v3Pt))
                    continue;

                // Viewing transformations
                v1Pt = multiplyMatrixVecPt(toCVV, v1Pt);
                v2Pt = multiplyMatrixVecPt(toCVV, v2Pt);
                v3Pt = multiplyMatrixVecPt(toCVV, v3Pt);

                if (mainScene.cullingEnabled && frustumCull(v1Pt, v2Pt, v3Pt))
                    continue;

                if (inst.type == InstanceType::WIREFRAME)
                {
                    // Changes should be made after all edges' call, using temps
                    ClipVertex v1Base1{v1Pt, v1.color};
                    ClipVertex v2Base1{v2Pt, v2.color};
                    ClipVertex v2Base2{v2Pt, v2.color};
                    ClipVertex v3Base2{v3Pt, v3.color};
                    ClipVertex v1Base3{v1Pt, v1.color};
                    ClipVertex v3Base3{v3Pt, v3.color};
                    bool is12Visible = clipLine(v1Base1, v2Base1);
                    bool is23Visible = clipLine(v2Base2, v3Base2);
                    bool is31Visible = clipLine(v3Base3, v1Base3);

                    perspectiveDivide(v1Base1.pos);
                    perspectiveDivide(v2Base1.pos);
                    perspectiveDivide(v2Base2.pos);
                    perspectiveDivide(v3Base2.pos);
                    perspectiveDivide(v1Base3.pos);
                    perspectiveDivide(v3Base3.pos);

                    PixelVP v11Vp = cvvToViewport(cam, v1Base1.pos);
                    PixelVP v21Vp = cvvToViewport(cam, v2Base1.pos);
                    PixelVP v22Vp = cvvToViewport(cam, v2Base2.pos);
                    PixelVP v32Vp = cvvToViewport(cam, v3Base2.pos);
                    PixelVP v13Vp = cvvToViewport(cam, v1Base3.pos);
                    PixelVP v33Vp = cvvToViewport(cam, v3Base3.pos);

                    v11Vp.color = v1Base1.color;
                    v21Vp.color = v2Base1.color;
                    v22Vp.color = v2Base2.color;
                    v32Vp.color = v3Base2.color;
                    v13Vp.color = v1Base3.color;
                    v33Vp.color = v3Base3.color;

                    if (is12Visible)
                        rasterizeLine(buffer, v11Vp, v21Vp, cam.horRes, cam.verRes);
                    if (is23Visible)
                        rasterizeLine(buffer, v22Vp, v32Vp, cam.horRes, cam.verRes);
                    if (is31Visible)
                        rasterizeLine(buffer, v33Vp, v13Vp, cam.horRes, cam.verRes);
                }
                else if (inst.type == InstanceType::SOLID)
                {
                    perspectiveDivide(v1Pt);
                    perspectiveDivide(v2Pt);
                    perspectiveDivide(v3Pt);

                    PixelVP v1Vp = cvvToViewport(cam, v1Pt);
                    PixelVP v2Vp = cvvToViewport(cam, v2Pt);
                    PixelVP v3Vp = cvvToViewport(cam, v3Pt);
                    v1Vp.color = v1.color;
                    v2Vp.color = v2.color;
                    v3Vp.color = v3.color;
                    rasterizeTriangle(buffer, v1Vp, v2Vp, v3Vp, cam.horRes, cam.verRes);
                }
            }
        }
        valueCorrection(buffer);
        output(buffer, cam.outName, cam.horRes, cam.verRes);
    }
    auto endTime = std::chrono::steady_clock::now();
    double elapsedTime = std::chrono::duration<double>(endTime - startTime).count();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "--------------------\n";
    std::cout << "Number of output(s): " << mainScene.cameras.size() << '\n';
    std::cout << "Elapsed time: " << elapsedTime << " second(s)\n";
    std::cout << "--------------------\n";

    return 0;
}