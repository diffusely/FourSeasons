#include "Texture.h"

#include <SDL3/SDL.h>
#include <stb_image.h>

bool Texture::Create(Texture &texture, const char *path)
{
    stbi_set_flip_vertically_on_load(true);

    int channels = 0;
    unsigned char* data = stbi_load(path, &texture.width, &texture.height, &channels, 4);
    if (!data) {
        SDL_Log("Failed to load texture %s: %s", path, stbi_failure_reason());
        return false;
    }

    glGenTextures(1, &texture.id);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // SRGB: the GPU converts colors to linear light when we read the texture
    glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, texture.width, texture.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);

    return true;
}

void Texture::Bind(Texture &texture, GLuint slot)
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, texture.id);
}

void Texture::Destroy(Texture &texture)
{
    if (texture.id != 0)
        glDeleteTextures(1, &texture.id);
    texture.id = 0;
}
