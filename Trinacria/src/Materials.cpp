#include "Trinacria/Materials.h"
#include "Trinacria/Renderer.h"

void TRCN_CORE_NAMESPACE::Material::SetUniforms(int materialIndex) const
{
    Renderer::GetObjectShader().Bind();

    Renderer::GetObjectShader().SetUniformVec3(std::format("u_Materials[{}].ambient",
        materialIndex).c_str(), Ambient);

    Renderer::GetObjectShader().SetUniformVec3(std::format("u_Materials[{}].diffuse",
        materialIndex).c_str(), Diffuse);

    Renderer::GetObjectShader().SetUniformVec3(std::format("u_Materials[{}].specular",
        materialIndex).c_str(), Specular);

    Renderer::GetObjectShader().SetUniformFloat(std::format("u_Materials[{}].shininess",
        materialIndex).c_str(), Shininess);
}