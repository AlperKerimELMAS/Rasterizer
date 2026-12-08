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

        /*
        for (RGB &color : colors)
            color = mainScene.bgColor;

        valueCorrection(colors);
        output(colors, cam.outName, cam.horRes, cam.verRes); 
        */
    }

    return 0;
}