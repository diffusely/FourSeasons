#include "UBO.h"

void UBO::Create(UBO &ubo, GLsizeiptr size, GLuint slot)
{
    glGenBuffers(1, &ubo.id);
    glBindBuffer(GL_UNIFORM_BUFFER, ubo.id);
    glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, slot, ubo.id);
}

void UBO::Update(UBO &ubo, const void *data, GLsizeiptr size)
{
    glBindBuffer(GL_UNIFORM_BUFFER, ubo.id);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, size, data);
}

void UBO::Destroy(UBO &ubo)
{
    if (ubo.id != 0)
        glDeleteBuffers(1, &ubo.id);
    ubo.id = 0;
}
