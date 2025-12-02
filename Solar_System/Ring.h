#ifndef RING_H
#define RING_H

// Pastikan tipe GL tersedia
#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>
#include "BufferObjects.h"

class Ring
{
public:
    Ring(float inner, float outer, float thickness, glm::vec3 ringOrigin, int ringSegments);
    ~Ring();

    void generateBuffers();
    void draw();

    glm::mat4 modelMatrix;

    // Accessor (beberapa kode mungkin memanggil getVAO)
    GLuint getVAO() const { return VAO; }

private:
    float innerRadius;
    float outerRadius;
    float thickness;
    glm::vec3 origin;
    int segments;

    GLuint VAO;

    // vertices: interleaved floats: pos(3), normal(3), uv(2) => 8 floats per vertex
    std::vector<float> vertices;
    // indices must be GLuint for OpenGL element buffer
    std::vector<GLuint> indices;

    BufferObjects<GLfloat> VBO;
    BufferObjects<GLuint> IBO;

    void makeVertices();
};

#endif
