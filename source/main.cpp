#include <iostream>
#include <string>
#include "parser.h"
#include "scene.h"
#include "output.h"
#include "transform.h"
#include "clipping_culling.h"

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
        std::vector<RGB> colors(cam.horRes * cam.verRes);
        for(RGB& color : colors)
            color = mainScene.bgColor;
        
        
        
        valueCorrection(colors);
        output(colors, cam.outName, cam.horRes, cam.verRes);
    }

    return 0;
}