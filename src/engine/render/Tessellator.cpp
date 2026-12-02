#include "Tessellator.h"

#include <glad/glad.h>

#include "src/logger/Logger.h"

Tessellator::Tessellator()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, EBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, x)));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, r)));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, u)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

Tessellator& Tessellator::getInstance()
{
    static Tessellator instance;
    return instance;
}

void Tessellator::clear()
{
    vertices.clear();
    indices.clear();
    vertexCount = 0;
    offset = 0;
}

void Tessellator::init()
{
    clear();
    r = 1.0F;
    g = 1.0F;
    b = 1.0F;

    u = 1.0F;
    v = 1.0F;
}

void Tessellator::vertex(const float x, const float y, const float z)
{
    vertices.push_back({.x = x, .y = y, .z = z, .r = r, .g = g, .b = b, .u = u, .v = v});

    vertexCount++;
}

void Tessellator::color(float r, float g, float b)
{
    this->r = r;
    this->g = g;
    this->b = b;
}

void Tessellator::tex(float u, float v)
{
    this->u = u;
    this->v = v;
}

void Tessellator::append(const std::vector<unsigned int>& indices)
{
    if (indices.size() % 3 != 0)
    {
        Logger::error("Tesselator.append(): Invalid index count provided.");
        return;
    }

    for (const unsigned int i : indices)
    {
        if (i >= vertexCount - offset)
        {
            Logger::error("Tesselator.append(): Invalid index provided.");
            return;
        }
    }

    for (const unsigned int i : indices)
    {
        this->indices.push_back(i + offset);
    }

    offset = vertexCount;
}

void Tessellator::flush()
{
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(Vertex) * vertices.size()), vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER , EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), indices.data(), GL_DYNAMIC_DRAW);

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);

    clear();
}
