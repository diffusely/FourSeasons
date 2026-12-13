#pragma once

#include <cstddef>
#include <type_traits>

#include <glad/gl.h>
#include <glm/glm.hpp>

template <typename T>
constexpr bool IsVertexAttribute =
    std::is_same_v<T, float> ||
    std::is_same_v<T, glm::vec2> ||
    std::is_same_v<T, glm::vec3> ||
    std::is_same_v<T, glm::vec4>;

struct VAO
{
    GLuint id = 0;

    static void Create(VAO& vao);
    static void Bind(VAO& vao);
    static void SetAttribute(GLuint index, GLuint size, GLsizei stride, size_t offset);
    static void Destroy(VAO& vao);

    template <typename... Attributes>
    static void SetLayout()
    {
        static_assert(sizeof...(Attributes) > 0, "SetLayout needs at least one attribute");
        static_assert((IsVertexAttribute<Attributes> && ...), "Use only float, glm::vec2, glm::vec3 or glm::vec4");

        const GLsizei stride = static_cast<GLsizei>((sizeof(Attributes) + ...));
        GLuint index = 0;
        size_t offset = 0;

        (AddAttribute<Attributes>(index, stride, offset), ...);
    }

private:
    template <typename T>
    static void AddAttribute(GLuint& index, GLsizei stride, size_t& offset)
    {
        const GLuint size = static_cast<GLuint>(sizeof(T) / sizeof(float));

        SetAttribute(index, size, stride, offset);

        index++;
        offset += sizeof(T);
    }
};
