#include "PostProcess.h"

bool PostProcess::Create(PostProcess &post)
{
    if (!Shader::CreateFromFiles(post.shader, "shaders/post.vert", "shaders/post.frag"))
        return false;

    VAO::Create(post.vao);
    return true;
}

void PostProcess::Draw(PostProcess &post, Framebuffer &scene, float exposure)
{
    glDisable(GL_DEPTH_TEST);
    Shader::Bind(post.shader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, scene.color);
    Shader::SetInt(post.shader, "uScene", 0);
    Shader::SetFloat(post.shader, "uExposure", exposure);

    VAO::Bind(post.vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEnable(GL_DEPTH_TEST);
}

void PostProcess::Destroy(PostProcess &post)
{
    Shader::Destroy(post.shader);
    VAO::Destroy(post.vao);
}
