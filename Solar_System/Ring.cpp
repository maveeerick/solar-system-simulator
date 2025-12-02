#include "GL/glew.h"
#include "GLFW/glfw3.h"

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Ring.h"
#include <iostream>

Ring::Ring(float inner, float outer, float thickness, glm::vec3 ringOrigin, int ringSegments)
    : innerRadius(inner), outerRadius(outer), thickness(thickness),
      origin(ringOrigin), segments(ringSegments)
{
    modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, origin);

    makeVertices();
}

void Ring::makeVertices()
{
    vertices.clear();
    indices.clear();

    // Generate flat ring lying on XZ plane (Y=0)
    // TOP face (Y = +thickness/2)
    // BOTTOM face (Y = -thickness/2)

    float halfThick = thickness * 0.5f;

    for (int i = 0; i <= segments; i++)
    {
        float angle = (float)i / (float)segments * 2.0f * 3.14159265359f;
        float cosA = cos(angle);
        float sinA = sin(angle);

        // Outer ring point
        float xOuter = outerRadius * cosA;
        float zOuter = outerRadius * sinA;

        // Inner ring point
        float xInner = innerRadius * cosA;
        float zInner = innerRadius * sinA;

        // UV mapping: u = angle progression, v = radial (0=inner, 1=outer)
        float u = (float)i / (float)segments;

        // ========== TOP FACE (Normal pointing UP) ==========
        // Outer vertex TOP
        vertices.push_back(xOuter);           // pos x
        vertices.push_back(halfThick);        // pos y (TOP)
        vertices.push_back(zOuter);           // pos z
        vertices.push_back(0.0f);             // normal x
        vertices.push_back(1.0f);             // normal y (UP)
        vertices.push_back(0.0f);             // normal z
        vertices.push_back(u);                // uv u
        vertices.push_back(1.0f);             // uv v (outer = 1)

        // Inner vertex TOP
        vertices.push_back(xInner);
        vertices.push_back(halfThick);
        vertices.push_back(zInner);
        vertices.push_back(0.0f);
        vertices.push_back(1.0f);             // normal UP
        vertices.push_back(0.0f);
        vertices.push_back(u);
        vertices.push_back(0.0f);             // uv v (inner = 0)

        // ========== BOTTOM FACE (Normal pointing DOWN) ==========
        // Outer vertex BOTTOM
        vertices.push_back(xOuter);
        vertices.push_back(-halfThick);       // pos y (BOTTOM)
        vertices.push_back(zOuter);
        vertices.push_back(0.0f);
        vertices.push_back(-1.0f);            // normal DOWN
        vertices.push_back(0.0f);
        vertices.push_back(u);
        vertices.push_back(1.0f);

        // Inner vertex BOTTOM
        vertices.push_back(xInner);
        vertices.push_back(-halfThick);
        vertices.push_back(zInner);
        vertices.push_back(0.0f);
        vertices.push_back(-1.0f);            // normal DOWN
        vertices.push_back(0.0f);
        vertices.push_back(u);
        vertices.push_back(0.0f);
    }

    // Generate indices for TOP and BOTTOM faces
    for (int i = 0; i < segments; i++)
    {
        int base = i * 4; // 4 vertices per segment (2 top, 2 bottom)

        // TOP face triangles
        indices.push_back(base + 0);      // outer top
        indices.push_back(base + 1);      // inner top
        indices.push_back(base + 4);      // next outer top

        indices.push_back(base + 4);
        indices.push_back(base + 1);
        indices.push_back(base + 5);      // next inner top

        // BOTTOM face triangles (reverse winding for correct culling)
        indices.push_back(base + 2);      // outer bottom
        indices.push_back(base + 6);      // next outer bottom
        indices.push_back(base + 3);      // inner bottom

        indices.push_back(base + 6);
        indices.push_back(base + 7);      // next inner bottom
        indices.push_back(base + 3);
    }
}

void Ring::generateBuffers()
{
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // VBO
    VBO.createBO();
    VBO.bindBO(GL_ARRAY_BUFFER);
    VBO.addData(vertices);
    VBO.uploadDataToGPU(GL_STATIC_DRAW);

    // IBO / EBO
    IBO.createBO();
    IBO.bindBO(GL_ELEMENT_ARRAY_BUFFER);
    IBO.addData(indices);
    IBO.uploadDataToGPU(GL_STATIC_DRAW);

    GLsizei stride = 8 * sizeof(GLfloat);

    // POSITION
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

    // NORMAL
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(GLfloat)));

    // TEXCOORD
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(GLfloat)));

    glBindVertexArray(0);
}

void Ring::draw()
{
    if (VAO == 0 || indices.empty())
        return;

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

Ring::~Ring()
{
    if (VAO != 0)
        glDeleteVertexArrays(1, &VAO);

    VBO.deleteBO();
    IBO.deleteBO();
}
