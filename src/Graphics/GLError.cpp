#include "GLError.h"
#include <glad/gl.h>
#include <SDL3/SDL.h>

void CheckGLError(const char *place)
{
    GLenum error = glGetError();
    while (error != GL_NO_ERROR) {
        SDL_Log("OpenGL error 0x%X at %s", error, place);
        error = glGetError();
    }
}