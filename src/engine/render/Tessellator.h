#ifndef FLATCRAFT_TESSELLATOR_H
#define FLATCRAFT_TESSELLATOR_H
#include <vector>


class Tessellator
{
private:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;

    struct Vertex
    {
        float x, y, z;
        float r, g, b;
        float u, v;
    };

    float r = 1.0F;
    float g = 1.0F;
    float b = 1.0F;

    float u = 1.0F;
    float v = 1.0F;

    int vertexCount = 0;
    int offset = 0;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
protected:
    Tessellator();
public:
    Tessellator(Tessellator &other) = delete;
    void operator=(const Tessellator &) = delete;

    static Tessellator& getInstance();

    void clear();
    void init();
    void vertex(float x, float y, float z);
    void color(float r, float g, float b);
    void tex(float u, float v);
    void append(const std::vector<unsigned int>& indices);
    void flush();
};


#endif
