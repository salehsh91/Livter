
#pragma once

#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>

struct OBJ_Model
{
    std::vector<float> vertices;
};

struct OBJ_Index
{
    int position = 0;
    int texCoord = 0;
};

inline int ResolveOBJIndex(int index, size_t count)
{
    if (index > 0)
        return index - 1;

    if (index < 0)
        return static_cast<int>(count) + index;

    return -1;
}

inline bool LoadOBJ(const std::string& path, OBJ_Model& model)
{
    std::ifstream file(path);

    if (!file.is_open())
        return false;

    std::vector<float> positions;
    std::vector<float> texCoords;

    std::string line;

    model.vertices.clear();

    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string type;

        stream >> type;

        if (type == "v")
        {
            float x, y, z;

            if (!(stream >> x >> y >> z))
                return false;

            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);
        }
        else if (type == "vt")
        {
            float u, v;

            if (!(stream >> u >> v))
                return false;

            texCoords.push_back(u);
            texCoords.push_back(v);
        }
        else if (type == "f")
        {
            std::vector<OBJ_Index> face;
            std::string token;

            while (stream >> token)
            {
                OBJ_Index index;

                size_t firstSlash = token.find('/');
                size_t secondSlash = token.find('/', firstSlash == std::string::npos
                    ? firstSlash : firstSlash + 1);

                try
                {
                    index.position = std::stoi(
                        token.substr(0, firstSlash)
                    );

                    if (firstSlash != std::string::npos &&
                        secondSlash != firstSlash + 1)
                    {
                        size_t uvEnd = secondSlash == std::string::npos
                            ? std::string::npos
                            : secondSlash - firstSlash - 1;

                        index.texCoord = std::stoi(
                            token.substr(firstSlash + 1, uvEnd)
                        );
                    }
                }
                catch (...)
                {
                    return false;
                }

                int p = ResolveOBJIndex(index.position, positions.size() / 3);
                int t = index.texCoord == 0
                    ? -1
                    : ResolveOBJIndex(index.texCoord, texCoords.size() / 2);

                if (p < 0 || p >= static_cast<int>(positions.size() / 3))
                    return false;

                if (index.texCoord != 0 &&
                    (t < 0 || t >= static_cast<int>(texCoords.size() / 2)))
                    return false;

                face.push_back({p, t});
            }

            if (face.size() < 3)
                return false;

            // Triangulation: مثلث‌سازی وجه
            for (size_t i = 1; i + 1 < face.size(); i++)
            {
                OBJ_Index triangle[3] = {
                    face[0],
                    face[i],
                    face[i + 1]
                };

                for (const OBJ_Index& vertex : triangle)
                {
                    size_t p = static_cast<size_t>(vertex.position) * 3;

                    model.vertices.push_back(positions[p]);
                    model.vertices.push_back(positions[p + 1]);
                    model.vertices.push_back(positions[p + 2]);

                    // رنگ سفید
                    model.vertices.push_back(1.0f);
                    model.vertices.push_back(1.0f);
                    model.vertices.push_back(1.0f);

                    // Texture coordinates
                    if (vertex.texCoord >= 0)
                    {
                        size_t t = static_cast<size_t>(vertex.texCoord) * 2;

                        model.vertices.push_back(texCoords[t]);
                        model.vertices.push_back(texCoords[t + 1]);
                    }
                    else
                    {
                        model.vertices.push_back(0.0f);
                        model.vertices.push_back(0.0f);
                    }
                }
            }
        }
    }

    return !model.vertices.empty();
}
