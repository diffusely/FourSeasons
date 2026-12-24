#include "Framebuffer.h"
#include <SDL3/SDL.h>

bool Framebuffer::Create(Framebuffer &fb, int width, int height)
{
    // Safe to call again when the window size changes
    Destroy(fb);
    fb.width = width;
    fb.height = height;

    // Color: 16-bit floats, so values can be above 1.0
    glGenTextures(1, &fb.color);
    glBindTexture(GL_TEXTURE_2D, fb.color);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Depth: needed for the depth test
    glGenRenderbuffers(1, &fb.depth);
    glBindRenderbuffer(GL_RENDERBUFFER, fb.depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);

    // Attach both to the framebuffer
    glGenFramebuffers(1, &fb.id);
    glBindFramebuffer(GL_FRAMEBUFFER, fb.id);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fb.color, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, fb.depth);

    bool ok = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    Unbind();

    if (!ok) {
        SDL_Log("Framebuffer is not complete");
        Destroy(fb);
    }
    return ok;
}

void Framebuffer::Bind(Framebuffer &fb)
{
    glBindFramebuffer(GL_FRAMEBUFFER, fb.id);
}

void Framebuffer::Unbind()
{
    // 0 = the window itself
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::Destroy(Framebuffer &fb)
{
    if (fb.id != 0)
        glDeleteFramebuffers(1, &fb.id);
    if (fb.color != 0)
        glDeleteTextures(1, &fb.color);
    if (fb.depth != 0)
        glDeleteRenderbuffers(1, &fb.depth);
    fb.id = 0;
    fb.color = 0;
    fb.depth = 0;
}