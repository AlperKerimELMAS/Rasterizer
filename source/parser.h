#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <cstddef>
#include "scene.h"

 class SceneParser {
    public:
        explicit SceneParser(const std::string &filePath);
        Scene parseScene();

    private:
        std::string filePath{};
        std::string text{};
        int pos = 0;
        int textSize = 0;

        [[noreturn]] void error(const std::string& msg);
        void skipWhitespace();
        char peek();
        void expect(char ch);
        bool hasNext(char closingCh);
        
        std::string parseString();
        double parseDouble();
        int parseInt();
        bool parseBool();
        Param3D parseParam3D();
        RGB parseRGB();

        void parseImagePlane(Camera &cam);
        Camera parseCamera();
        Vertex parseVertex();
        Translation parseTranslation();
        Scaling parseScaling();
        Rotation parseRotation();
        Triangle parseTriangle();
        Mesh parseMesh();
        Transformation parseTransformation();
        Instance parseInstance();
 };

#endif