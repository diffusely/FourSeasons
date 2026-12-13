#include "VAO.h"

void VAO::Create(VAO& vao)
{
    glGenVertexArrays(1, &vao.id);
}

void VAO::Bind(VAO& vao)
{
    glBindVertexArray(vao.id);
}

void VAO::SetAttribute(GLuint index, GLuint size, GLsizei stride, size_t offset)
{
    glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride, (void *)offset);
    glEnableVertexAttribArray(index);
}

void VAO::Destroy(VAO& vao)
{
    if (vao.id != 0)
        glDeleteVertexArrays(1, &vao.id);
    vao.id = 0;
}
