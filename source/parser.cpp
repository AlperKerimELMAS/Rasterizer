#include "parser.h"
#include <cctype>
#include <string>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include "scene.h"

SceneParser::SceneParser(const std::string &filePath) : filePath(filePath), pos(0), textSize(0) {}

void SceneParser::error(const std::string &msg)
{
    std::cerr << "JSON Parser Error (pos " << pos << "): " << msg << '\n';
    std::exit(1);
}

void SceneParser::skipWhitespace()
{
    while (pos < textSize && std::isspace(static_cast<unsigned char>(text[pos])))
        pos++;
}

char SceneParser::peek()
{
    skipWhitespace();
    if (pos >= textSize)
        return '\0';
    return text[pos];
}

void SceneParser::expect(char ch)
{
    skipWhitespace();
    if (pos >= textSize || text[pos] != ch)
        error(std::string("Expected ") + ch);
    pos++;
}

bool SceneParser::hasNext(char closingCh)
{
    char ch = peek();
    if (ch == ',')
    {
        pos++;
        return true;
    }
    if (ch == closingCh)
    {
        pos++;
        return false;
    }
    error(std::string("Unexpected character ") + ch);
    return false;
}

std::string SceneParser::parseString()
{
    expect('"');
    int start = pos;
    int end = text.find('"', pos);
    if (end == std::string::npos)
        error("String is not terminated");

    std::string parsedStr = text.substr(start, end - start);
    pos = end + 1;
    return parsedStr;
}

double SceneParser::parseDouble()
{
    skipWhitespace();
    int start = pos;

    while (pos < textSize)
    {
        char ch = text[pos];
        if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '-' || ch == '+' || ch == '.' || ch == 'e' || ch == 'E')
            pos++;
        else
            break;
    }
    if (pos == start)
        error("Expected double");

    return std::stod(text.substr(start, pos - start));
}

int SceneParser::parseInt()
{
    skipWhitespace();
    int start = pos;

    if (pos < textSize && (text[pos] == '-' || text[pos] == '+'))
        pos++;

    while (pos < textSize)
    {
        char ch = text[pos];
        if (std::isdigit(static_cast<unsigned char>(ch)))
            pos++;
        else
            break;
    }
    if (pos == start)
        error("Expected integer");

    return std::stoi(text.substr(start, pos - start));
}

bool SceneParser::parseBool()
{
    skipWhitespace();
    if (text.compare(pos, 4, "true") == 0)
    {
        pos += 4;
        return true;
    }
    if (text.compare(pos, 5, "false") == 0)
    {
        pos += 5;
        return false;
    }
    error("Expected boolean");
}

Param3D SceneParser::parseParam3D()
{
    Param3D p3D{};
    expect('[');
    p3D.x = parseDouble();
    expect(',');
    p3D.y = parseDouble();
    expect(',');
    p3D.z = parseDouble();
    expect(']');
    return p3D;
}

RGB SceneParser::parseRGB()
{
    RGB rgb{};
    expect('[');
    rgb.red = parseDouble();
    expect(',');
    rgb.green = parseDouble();
    expect(',');
    rgb.blue = parseDouble();
    expect(']');
    return rgb;
}

void SceneParser::parseImagePlane(Camera &cam)
{
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "left")
            cam.left = parseDouble();
        else if (key == "right")
            cam.right = parseDouble();
        else if (key == "bottom")
            cam.bottom = parseDouble();
        else if (key == "top")
            cam.top = parseDouble();
        else if (key == "near")
            cam.near = parseDouble();
        else if (key == "far")
            cam.far = parseDouble();
        else if (key == "horRes")
            cam.horRes = parseInt();
        else if (key == "verRes")
            cam.verRes = parseInt();
        else
            error(std::string("Unknown imagePlane attribute ") + key);

        if (!hasNext('}'))
            break;
    }
}

Camera SceneParser::parseCamera()
{
    Camera cam{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return cam;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            cam.id = parseInt();
        else if (key == "type")
        {
            std::string type = parseString();
            cam.projectType = (type == "perspective") ? ProjectionType::PERSPECTIVE : ProjectionType::ORTHOGRAPHIC;
        }
        else if (key == "position")
            cam.pos = parseParam3D();
        else if (key == "gaze")
            cam.gaze = parseParam3D();
        else if (key == "up")
            cam.v = parseParam3D();
        else if (key == "imagePlane")
            parseImagePlane(cam);
        else if (key == "outputName")
            cam.outName = parseString();
        else
            error("Unknown camera key");

        if (!hasNext('}'))
            break;
    }
    cam.u = crossProduct(cam.gaze, cam.v);
    cam.v = crossProduct(cam.u, cam.gaze);
    cam.w = scaleParam(cam.gaze, -1);
    normalize(cam.u);
    normalize(cam.v);
    normalize(cam.w);
    return cam;
}

Vertex SceneParser::parseVertex()
{
    Vertex v{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return v;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            v.id = parseInt();
        else if (key == "position")
            v.pos = parseParam3D();
        else if (key == "color")
            v.color = parseRGB();
        else
            error(std::string("Unknown vertex key ") + key);

        if (!hasNext('}'))
            break;
    }
    return v;
}

Translation SceneParser::parseTranslation()
{
    Translation tr{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return tr;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            tr.id = parseInt();
        else if (key == "value")
            tr.t = parseParam3D();
        else
            error(std::string("Unknown translation key ") + key);

        if (!hasNext('}'))
            break;
    }
    return tr;
}

Scaling SceneParser::parseScaling()
{
    Scaling sc{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return sc;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            sc.id = parseInt();
        else if (key == "value")
            sc.s = parseParam3D();
        else
            error(std::string("Unknown scaling key ") + key);

        if (!hasNext('}'))
            break;
    }
    return sc;
}

Rotation SceneParser::parseRotation()
{
    Rotation rt{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return rt;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            rt.id = parseInt();
        else if (key == "angle")
            rt.angle = parseDouble();
        else if (key == "axis")
            rt.axis = parseParam3D();
        else
            error(std::string("Unknown rotation key ") + key);

        if (!hasNext('}'))
            break;
    }
    return rt;
}

Triangle SceneParser::parseTriangle()
{
    Triangle tr{};
    expect('[');
    tr.v1 = parseInt();
    expect(',');
    tr.v2 = parseInt();
    expect(',');
    tr.v3 = parseInt();
    expect(']');
    return tr;
}

Mesh SceneParser::parseMesh()
{
    Mesh m{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return m;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            m.id = parseInt();
        else if (key == "triangles")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    m.triangles.push_back(parseTriangle());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else
            error(std::string("Unknown mesh key ") + key);

        if (!hasNext('}'))
            break;
    }
    return m;
}

Transformation SceneParser::parseTransformation()
{
    Transformation tf{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return tf;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            tf.id = parseInt();
        else if (key == "type")
        {
            std::string type = parseString();
            if (type == "translation")
                tf.type = TransformationType::TRANSLATION;
            else if (type == "rotation")
                tf.type = TransformationType::ROTATION;
            else if (type == "scaling")
                tf.type = TransformationType::SCALING;
            else
                error(std::string("Unknown transformation type ") + type);
        }
        else
            error(std::string("Unknown transformation key ") + key);

        if (!hasNext('}'))
            break;
    }
    return tf;
}

Instance SceneParser::parseInstance()
{
    Instance ins{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return ins;
    }
    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "id")
            ins.id = parseInt();
        else if (key == "meshId")
            ins.meshID = parseInt();
        else if (key == "type")
        {
            std::string type = parseString();
            ins.type = (type == "wireframe") ? InstanceType::WIREFRAME : InstanceType::SOLID;
        }
        else if (key == "transformations")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    ins.transformations.push_back(parseTransformation());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else
            error(std::string("Unknown instance key ") + key);

        if (!hasNext('}'))
            break;
    }
    return ins;
}

Scene SceneParser::parseScene()
{
    std::ifstream in(filePath);
    if (!in)
        error("Cannot open JSON file");

    std::ostringstream stringstream;
    stringstream << in.rdbuf();

    text = stringstream.str();
    pos = 0;
    textSize = text.size();

    Scene scene{};
    expect('{');
    if (peek() == '}')
    {
        pos++;
        return scene;
    }

    while (true)
    {
        std::string key = parseString();
        expect(':');

        if (key == "backgroundColor")
            scene.bgColor = parseRGB();
        else if (key == "culling_enabled")
            scene.cullingEnabled = parseBool();
        else if (key == "cameras")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.cameras.push_back(parseCamera());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "vertices")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.vertices.push_back(parseVertex());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "translations")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.translations.push_back(parseTranslation());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "scalings")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.scalings.push_back(parseScaling());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "rotations")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.rotations.push_back(parseRotation());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "meshes")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.meshes.push_back(parseMesh());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else if (key == "instances")
        {
            expect('[');
            if (peek() == ']')
                pos++;
            else
            {
                while (true)
                {
                    scene.instances.push_back(parseInstance());
                    if (!hasNext(']'))
                        break;
                }
            }
        }
        else
            error(std::string("Unknown scene key") + key);

        if (!hasNext('}'))
            break;
    }
    return scene;
}