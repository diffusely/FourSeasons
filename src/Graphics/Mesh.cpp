#include "Mesh.h"

void Mesh::Create(Mesh &mesh, const std::vector<float> &vertices, const std::vector<GLuint> &indices)
{
    VAO::Create(mesh.vao);
    VAO::Bind(mesh.vao);
    VBO::Create(mesh.vbo, vertices.data(), vertices.size() * sizeof(float));
    EBO::Create(mesh.ebo, indices.data(), (GLsizei)indices.size());
    VAO::SetLayout<glm::vec3, glm::vec3, glm::vec2>();
}

void Mesh::Draw(Mesh &mesh)
{
    VAO::Bind(mesh.vao);
    glDrawElements(GL_TRIANGLES, mesh.ebo.count, GL_UNSIGNED_INT, nullptr);
}

void Mesh::Destroy(Mesh &mesh)
{
    VAO::Destroy(mesh.vao);
    VBO::Destroy(mesh.vbo);
    EBO::Destroy(mesh.ebo);
}
