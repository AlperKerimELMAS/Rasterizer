#include <iostream>
#include <string>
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

    std::string inputPath = argv[1];
    SceneParser parser(inputPath);
    Scene mainScene = parser.parseScene();

    for (const Camera &cam : mainScene.cameras)
    {
        std::vector<DepthBuffer> buffer(cam.horRes * cam.verRes);

        // Initialize buffer
        for (DepthBuffer &node : buffer)
        {
            node.color = mainScene.bgColor;
            node.depth = 1.0;
        }

        for (const Instance &inst : mainScene.instances)
        {
            std::vector<Triangle> &triangles = mainScene.meshes[inst.meshID - 1].triangles;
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
                Matrix4 cameraTf = getCameraTfM4(cam);
                v1Pt = multiplyMatrixVecPt(cameraTf, v1Pt);
                v2Pt = multiplyMatrixVecPt(cameraTf, v2Pt);
                v3Pt = multiplyMatrixVecPt(cameraTf, v3Pt);

                if (mainScene.cullingEnabled && backfaceCull(cam.projectType, v1Pt, v2Pt, v3Pt))
                    continue;

                // Viewing transformations
                Matrix4 toCVV = (cam.projectType == ProjectionType::ORTHOGRAPHIC) ? getOrth2CvvM4(cam) : getP2CvvM4(cam);
                v1Pt = multiplyMatrixVecPt(toCVV, v1Pt);
                v2Pt = multiplyMatrixVecPt(toCVV, v2Pt);
                v3Pt = multiplyMatrixVecPt(toCVV, v3Pt);

                if (mainScene.cullingEnabled && frustumCull(v1Pt, v2Pt, v3Pt))
                    continue;

                if (inst.type == InstanceType::WIREFRAME)
                {
                    // perform clipping
                }

                perspectiveDivide(v1Pt);
                perspectiveDivide(v2Pt);
                perspectiveDivide(v3Pt);

                PixelVP v1Vp = cvvToViewport(cam, v1Pt);
                PixelVP v2Vp = cvvToViewport(cam, v2Pt);
                PixelVP v3Vp = cvvToViewport(cam, v3Pt);
                v1Vp.color = v1.color;
                v2Vp.color = v2.color;
                v3Vp.color = v3.color;

                if (inst.type == InstanceType::WIREFRAME)
                {
                    rasterizeLine(buffer, v1Vp, v2Vp, cam.horRes, cam.verRes);
                    rasterizeLine(buffer, v2Vp, v3Vp, cam.horRes, cam.verRes);
                    rasterizeLine(buffer, v3Vp, v1Vp, cam.horRes, cam.verRes);
                }
                else
                    rasterizeTriangle(buffer, v1Vp, v2Vp, v3Vp, cam.horRes, cam.verRes);
            }
        }
        std::vector<RGB> colors(cam.horRes * cam.verRes);
        int counter = 0;
        for (const DepthBuffer &bf : buffer)
            colors[counter++] = bf.color;

        valueCorrection(colors);
        output(colors, cam.outName, cam.horRes, cam.verRes);
    }

    return 0;
}