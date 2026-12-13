#include "VBO.h"

void VBO::Create(VBO &vbo, const void* data, GLsizeiptr size)
{
    glGenBuffers(1, &vbo.id);
    glBindBuffer(GL_ARRAY_BUFFER, vbo.id);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void VBO::Bind(VBO &vbo)
{
    glBindBuffer(GL_ARRAY_BUFFER, vbo.id);
}

void VBO::Destroy(VBO &vbo)
{
    if (vbo.id != 0)
        glDeleteBuffers(1, &vbo.id);
    vbo.id = 0;
}
