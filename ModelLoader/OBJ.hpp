
#pragma once

#include <vector>
#include <string>
#include <iostream>

#include "../Library/tiny_obj_loader.h"

class OBJLoader
{
public:

    std::vector<float> vertices;

    bool Load(const std::string& path)
    {
        tinyobj::ObjReader reader;

        tinyobj::ObjReaderConfig config;
        config.triangulate = true;

        if (!reader.ParseFromFile(path, config))
        {
            std::cerr << "OBJ Error: "
                      << reader.Error() << '\n';
            return false;
        }

        const auto& attrib = reader.GetAttrib();
        const auto& shapes = reader.GetShapes();
        const auto& materials = reader.GetMaterials();

        vertices.clear();

        for (const auto& shape : shapes)
        {
            const auto& mesh = shape.mesh;

            size_t indexOffset = 0;

            for (size_t face = 0;
                 face < mesh.num_face_vertices.size();
                 face++)
            {
                int materialID = mesh.material_ids[face];

                // Default color: White
                float r = 1.0f;
                float g = 1.0f;
                float b = 1.0f;

                // Read material color
                if (materialID >= 0 &&
                    materialID < static_cast<int>(materials.size()))
                {
                    const auto& material = materials[materialID];

                    r = material.diffuse[0];
                    g = material.diffuse[1];
                    b = material.diffuse[2];
                }

                unsigned char faceVertices =
                    mesh.num_face_vertices[face];

                for (int j = 0; j < faceVertices; j++)
                {
                    const auto& index =
                        mesh.indices[indexOffset + j];

                    // Position
                    if (index.vertex_index < 0)
                        return false;

                    size_t p =
                        static_cast<size_t>(index.vertex_index) * 3;

                    if (p + 2 >= attrib.vertices.size())
                        return false;

                    vertices.push_back(attrib.vertices[p]);
                    vertices.push_back(attrib.vertices[p + 1]);
                    vertices.push_back(attrib.vertices[p + 2]);

                    // Material Color
                    vertices.push_back(r);
                    vertices.push_back(g);
                    vertices.push_back(b);

                    // Texture Coordinates
                    if (index.texcoord_index >= 0)
                    {
                        size_t t =
                            static_cast<size_t>(index.texcoord_index) * 2;

                        if (t + 1 >= attrib.texcoords.size())
                            return false;

                        vertices.push_back(attrib.texcoords[t]);
                        vertices.push_back(attrib.texcoords[t + 1]);
                    }
                    else
                    {
                        vertices.push_back(0.0f);
                        vertices.push_back(0.0f);
                    }
                }

                indexOffset += faceVertices;
            }
        }

        if (vertices.empty())
            return false;

        return true;
    }

    size_t GetVertexCount() const
    {
        return vertices.size() / 8;
    }

    size_t GetTriangleCount() const
    {
        return GetVertexCount() / 3;
    }
};
