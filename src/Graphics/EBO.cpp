#include "EBO.h"

void EBO::Create(EBO &ebo, const GLuint *indices, GLsizei count)
{
    glGenBuffers(1, &ebo.id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo.id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(GLuint), indices, GL_STATIC_DRAW);
    ebo.count = count;
}

void EBO::Bind(EBO &ebo)
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo.id);
}

void EBO::Destroy(EBO &ebo)
{
    if (ebo.id != 0)
        glDeleteBuffers(1, &ebo.id);
    ebo.id = 0;
    ebo.count = 0;
}
