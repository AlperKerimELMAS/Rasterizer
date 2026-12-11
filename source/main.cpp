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

const bool SUPERSAMPLING_ON = true;
const int SUPERSAMPLINGcoeff = 4;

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

    for (Camera &cam : mainScene.cameras)
    {
        if (SUPERSAMPLING_ON)
        {
            cam.verRes *= SUPERSAMPLINGcoeff;
            cam.horRes *= SUPERSAMPLINGcoeff;
        }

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
                    // Passing 3 vertices but may get 6 different vertices after clipping
                    // First param(0,1,2) = v_i, second parameter(1,2,0) = (v_i + 1) % 3
                    ClipVertex array[3] = {{v1Pt, v1.color}, {v2Pt, v2.color}, {v3Pt, v3.color}};
                    for (int i = 0; i < 3; i++)
                    {
                        int indexFirstVer = i;
                        int indexSecondVer = (i + 1) % 3;
                        ClipVertex a = array[indexFirstVer];
                        ClipVertex b = array[indexSecondVer];

                        // Clipping is made before perspective divide
                        if (clipLine(a, b))
                        {
                            perspectiveDivide(a.pos);
                            perspectiveDivide(b.pos);
                            PixelVP aVp = cvvToViewport(cam, a.pos);
                            PixelVP bVp = cvvToViewport(cam, b.pos);
                            aVp.color = a.color;
                            bVp.color = b.color;
                            rasterizeLine(buffer, aVp, bVp, cam.horRes, cam.verRes, SUPERSAMPLING_ON, SUPERSAMPLINGcoeff);
                        }
                    }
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
        if (SUPERSAMPLING_ON)
        {
            int originalHorRes = cam.horRes / SUPERSAMPLINGcoeff;
            int originalVerRes = cam.verRes / SUPERSAMPLINGcoeff;
            std::vector<DepthBuffer> originalBuffer(originalHorRes * originalVerRes);
            double ssDivide = 1.0 / (SUPERSAMPLINGcoeff * SUPERSAMPLINGcoeff);
            for (int y = 0; y < originalVerRes; y++)
            {
                for (int x = 0; x < originalHorRes; x++)
                {
                    DepthBuffer avg{};
                    int notOrgIndex = SUPERSAMPLINGcoeff * (y * cam.horRes + x);

                    for (int j = 0; j < SUPERSAMPLINGcoeff; j++)
                        for (int k = 0; k < SUPERSAMPLINGcoeff; k++)
                            avg = bufferAdd(avg, buffer[notOrgIndex + j * cam.horRes + k]);

                    originalBuffer[y * originalHorRes + x] = bufferScale(avg, ssDivide);
                }
            }
            buffer = originalBuffer;
            cam.horRes = originalHorRes;
            cam.verRes = originalVerRes;
        }
        valueCorrection(buffer);
        output(buffer, cam.outName, cam.horRes, cam.verRes);
    }
    auto endTime = std::chrono::steady_clock::now();
    double elapsedTime = std::chrono::duration<double>(endTime - startTime).count();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "--------------------\n";
    std::cout << "Number of output(s): " << mainScene.cameras.size() << '\n';
    if (SUPERSAMPLING_ON)
        std::cout << "SuperSampling Anti-Aliasing (SSAA): " << (SUPERSAMPLINGcoeff * SUPERSAMPLINGcoeff) << "x\n";
    else
        std::cout << "SuperSampling Anti-Aliasing (SSAA): OFF\n";

    std::cout << "Elapsed time: " << elapsedTime << " second(s)\n";
    std::cout << "--------------------\n";

    return 0;
}