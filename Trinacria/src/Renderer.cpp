#include "Trinacria/Renderer.h"

#include <array>
#include <format>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>

#include "Trinacria/Animation.h"
#include "Trinacria/Sprite.h"
#include "Trinacria/log.h"

#include "Trinacria/shapesDatas.h"

#include <GLFW/glfw3.h>

#include "Trinacria/hud.h"
#include "Trinacria/lightSystem.h"

std::array<TRCN_CORE_NAMESPACE::Material, 32> TRCN_CORE_NAMESPACE::Renderer::_materials;

void TRCN_CORE_NAMESPACE::Renderer::Init(const glm::vec2& windowDimensions, GLFWwindow* window, bool antiAliasing)
{
    _openGLBuffer.Generate();
    _openGLBuffer.BindAll();

    OpenGLBuffer::VBOBufferData(MaxQuadVertices * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

    OpenGLBuffer::EBOBufferData(MaxQuadIndices * sizeof(uint32_t), nullptr, GL_DYNAMIC_DRAW);

    setupAttributes();

    // triangle setup

    _triangleOpenGLBuffer.Generate(false);
    _triangleOpenGLBuffer.BindAll();

    OpenGLBuffer::VBOBufferData(MaxTrianglesVertices, nullptr, GL_DYNAMIC_DRAW);

    setupAttributes();

    _quadBuffer.reserve(MaxQuadVertices);
    _quadIndexBuffer.reserve(MaxQuadIndices);

    _triangleBuffer.reserve(MaxTrianglesVertices);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    initScreen();

    _antiAliasing = antiAliasing;

    _colorAttachment.GenerateTexture();
    _frameBuffer.GenFrameBuffer();

    _rbo.Generate();

    if (!antiAliasing)
    {
        _colorAttachment.BoundTexImage(GL_RGBA, GL_RGBA, windowDimensions.x, windowDimensions.y,
           GL_UNSIGNED_BYTE, nullptr, GL_LINEAR);

        _frameBuffer.BindAttachTexture(GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _colorAttachment.GetId());
        glBindTexture(GL_TEXTURE_2D, _colorAttachment.GetId());

        _rbo.BoundStorage(GL_DEPTH24_STENCIL8, windowDimensions.x, windowDimensions.y);
        _frameBuffer.BoundAttachRenderBuffer(GL_STENCIL_ATTACHMENT, _rbo.GetId());
    }
    else
    {
        _samplesUsed = 8;

        glEnable(GL_MULTISAMPLE);

        _multiSampledTexture.GenerateTexture();
        _multiSampledTexture.Bind(GL_TEXTURE_2D_MULTISAMPLE);

        _multiSampledTexture.MultiSampleTexImage(_samplesUsed, GL_RGBA,
        windowDimensions.x, windowDimensions.y);

        _rbo.BoundMultiSampleStorage(GL_DEPTH24_STENCIL8, windowDimensions.x, windowDimensions.y, _samplesUsed);

        _multiSampledFrameBuffer.GenFrameBuffer();
        _multiSampledFrameBuffer.BindAttachTexture(GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_2D_MULTISAMPLE, _multiSampledTexture.GetId());

        _multiSampledFrameBuffer.BoundAttachRenderBuffer(GL_STENCIL_ATTACHMENT, _rbo.GetId());

        _colorAttachment.BoundTexImage(GL_RGBA, GL_RGBA, windowDimensions.x, windowDimensions.y,
        GL_UNSIGNED_BYTE, nullptr, GL_LINEAR);

        _frameBuffer.BindAttachTexture(GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
            _colorAttachment.GetId());

    }

    Shader::loadMaxTextures();
}
GLFWwindow* Trinacria::DSL::Renderer::CreateWindow(const glm::vec2& windowDimensions, const std::string& title)
{
    TRCN_DEPEND_START("Create Window");

    TRCN_DEPEND_ASSERT_MSG(glfwInit(), "Unable to init glfw");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    GLFWwindow* window = glfwCreateWindow(windowDimensions.x, windowDimensions.y, title.c_str(), nullptr, nullptr);

    if (window == nullptr)
    {
        std::cerr << "Unable to create window" << std::endl;
        glfwTerminate();
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "glad init did not go as expected" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    glViewport(0, 0, windowDimensions.x, windowDimensions.y);

    return window;
}

void TRCN_CORE_NAMESPACE::Renderer::LoadDefaultShaders()
{
    _objectShader.LoadDefaultShader(ShaderType::Quad);
    _screenShader.LoadDefaultShader(ShaderType::Screen);
    _shadowShader.LoadDefaultShader(ShaderType::Shadow);
}

void TRCN_CORE_NAMESPACE::Renderer::createQuad(
    const glm::vec2& position,
    Texture* texture,
    const glm::vec2& size,
    const glm::vec4& color,
    int materialIndex,
    const glm::mat4& transform,
    const QuadTexCoords& texCoords,
    ShadowType shadowType,
    float heightFromGround)
{
    if (_quadBuffer.size() >= MaxQuadVertices)
    {
        TRCN_LOG("Vertex buffer overflowed please start a new batch!");
        return;
    }

    if (_quadIndexBuffer.size() >= MaxQuadIndices)
    {
        TRCN_LOG("Index buffer overflowed please start a new batch!");
        return;
    }

    uint32_t textureIndex;

    if (!findTextureIndex(textureIndex, texture) && texture != nullptr)
    {
        if (!_textures.empty())
        {
            // the index for the new texture is equal to the last index + 1

            textureIndex = _textures[_textures.size() - 1].second + 1;
        }
        else
        {
            textureIndex = 1;
        }

        _textures.emplace_back(texture, textureIndex);

    }
    else if (texture == nullptr)
    {
        textureIndex = 0;
    }

    glm::vec2 p0 = glm::vec2(transform * glm::vec4(position, 1.f, 1.f));
    glm::vec2 p1 = glm::vec2(transform * glm::vec4(position + glm::vec2(size.x, 0.f), 1.f, 1.f));
    glm::vec2 p2 = glm::vec2(transform * glm::vec4(position + size, 1.f, 1.f));
    glm::vec2 p3 = glm::vec2(transform * glm::vec4(position + glm::vec2(0.f, size.y), 1.f, 1.f));

    _quadBuffer.emplace_back(p0, textureIndex, texCoords.Coord0, color, materialIndex, 0.f, shadowType, heightFromGround);
    _quadBuffer.emplace_back(p1, textureIndex, texCoords.Coord1, color, materialIndex, 0.f, shadowType, heightFromGround);
    _quadBuffer.emplace_back(p2, textureIndex, texCoords.Coord2, color, materialIndex, 1.f, shadowType, heightFromGround);
    _quadBuffer.emplace_back(p3, textureIndex, texCoords.Coord3, color, materialIndex, 1.f, shadowType, heightFromGround);

    const size_t offset = _quadBuffer.size() - 4;

    _quadIndexBuffer.push_back(offset);
    _quadIndexBuffer.push_back(offset + 1);
    _quadIndexBuffer.push_back(offset + 2);

    _quadIndexBuffer.push_back(offset + 2);
    _quadIndexBuffer.push_back(offset + 3);
    _quadIndexBuffer.push_back(offset);
}

void TRCN_CORE_NAMESPACE::Renderer::createQuad(
    const glm::vec2& position,
    Sprite* sprite,
    const glm::vec2& size,
    const glm::vec4& color,
    int materialIndex,
    const glm::mat4& transform,
    ShadowType shadowType,
    float heightFromGround)
{
    QuadTexCoords texCoords = sprite->GetTexCoords();
    texCoords.Normalize(sprite->GetParent()->GetWidth(), sprite->GetParent()->GetHeight());

    createQuad(position, sprite->GetParent(), size, color, materialIndex, transform, texCoords, shadowType, heightFromGround);
}


void TRCN_CORE_NAMESPACE::Renderer::CreateTriangle(const TriangleData& triangleData)
{
    if (triangleData.texture != nullptr)
    {
        createTriangle(-triangleData.transform.Pivot, triangleData.texture, triangleData.Orientation,
                       glm::vec2(1.f), triangleData.Color, triangleData.MaterialIndex,
                       triangleData.transform.GetMatrix(), triangleData.TexCoords, triangleData.shadowType,
                       triangleData.HeightFromGround);
    }
    else if (triangleData.sprite != nullptr)
    {
        createTriangle(-triangleData.transform.Pivot, triangleData.sprite, triangleData.Orientation,
                       glm::vec2(1.f), triangleData.Color, triangleData.MaterialIndex,
                       triangleData.transform.GetMatrix(), triangleData.shadowType, triangleData.HeightFromGround);
    }
    // using plain color
    else
    {
        createTriangle(-triangleData.transform.Pivot, Texture::NO_TEXTURE, triangleData.Orientation,
                       glm::vec2(1.f), triangleData.Color, triangleData.MaterialIndex,
                       triangleData.transform.GetMatrix(), triangleData.TexCoords, triangleData.shadowType, triangleData.HeightFromGround);
    }
}

void TRCN_CORE_NAMESPACE::Renderer::createTriangle(
    const glm::vec2& position,
    Texture* texture,
    TriangleOrientation orientation,
    const glm::vec2& size,
    const glm::vec4& color,
    int materialIndex,
    const glm::mat4& transform,
    const TriangleTexCoords& texCoords,
    ShadowType shadowType,
    float heightFromGround)
{
    if (_triangleBuffer.size() > MaxTrianglesVertices)
    {
        TRCN_LOG("Triangle vertex buffer overflowed please start a new batch!");
        return;
    }

    uint32_t textureIndex;

    if (!findTextureIndex(textureIndex, texture) && texture != nullptr)
    {
        if (!_textures.empty())
        {
            textureIndex = _textures[_textures.size() - 1].second + 1;
        }
        else
        {
            textureIndex = 1;
        }

        _textures.emplace_back(texture, textureIndex);

    }
    else if (texture == nullptr)
    {
        textureIndex = 0;
    }

    glm::vec2 p0 = transform * glm::vec4(position, 1.f, 1.f);
    glm::vec2 p3 = transform * glm::vec4(position.x, position.y + size.y, 1.f, 1.f);


    _triangleBuffer.emplace_back(p0, textureIndex, texCoords.Coord0, color, materialIndex, 0.f, shadowType, heightFromGround);

    if (orientation == TriangleOrientation::Orientation_LEFT)
    {
        glm::vec2 p1 = transform * glm::vec4(position.x - size.x, position.y, 1.f, 1.f);
        _triangleBuffer.emplace_back(p1, textureIndex,
            texCoords.Coord1, color, materialIndex, 0.f, shadowType, heightFromGround);
    }
    else if (orientation == TriangleOrientation::Orientation_RIGHT)
    {
        glm::vec2 p2 = transform * glm::vec4(position.x + size.x, position.y, 1.f, 1.f);
        _triangleBuffer.emplace_back(p2, textureIndex,
            texCoords.Coord1, color, materialIndex, 0.f, shadowType, heightFromGround);
    }

    _triangleBuffer.emplace_back(p3, textureIndex,
        texCoords.Coord2, color, materialIndex, 1.f, shadowType, heightFromGround);
}

void TRCN_CORE_NAMESPACE::Renderer::createTriangle(
    const glm::vec2& position,
    Sprite* sprite,
    TriangleOrientation orientation,
    const glm::vec2& size,
    const glm::vec4& color,
    int materialIndex,
    const glm::mat4& transform,
    ShadowType shadowType,
    float heightFromGround)
{
    TriangleTexCoords texCoords = sprite->GetTriangleTexCoords();
    texCoords.Normalize(sprite->GetParent()->GetWidth(), sprite->GetParent()->GetHeight());

    createTriangle(position, sprite->GetParent(), orientation, size, color, 0, transform, texCoords, shadowType, heightFromGround);
}

void TRCN_CORE_NAMESPACE::Renderer::drawInScreen(Shader& screenShader)
{
    if (_antiAliasing)
    {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, _multiSampledFrameBuffer.GetId());
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, _frameBuffer.GetId());

        glBlitFramebuffer(0, 0, _multiSampledTexture.GetWidth(), _multiSampledTexture.GetHeight(),
            0, 0, _colorAttachment.GetWidth(), _colorAttachment.GetHeight(), GL_COLOR_BUFFER_BIT, GL_NEAREST);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_BLEND);

        ClearColorBuffer(glm::vec3(1.f));

        _colorAttachment.Bind(GL_TEXTURE0, GL_TEXTURE_2D);

        screenShader.Bind();
        screenShader.SetUniformInt("u_ColorAttachment", 0);

        _screenOpenGLBuffer.BindVao();
    }
    else
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_BLEND);

        ClearColorBuffer(glm::vec3(1.f));

        screenShader.Bind();

        _screenOpenGLBuffer.BindVao();

        _colorAttachment.Bind(GL_TEXTURE0, GL_TEXTURE_2D);

        screenShader.SetUniformInt("u_ColorAttachment", 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, 6);

    if (_antiAliasing) _multiSampledFrameBuffer.Bind();
    else _frameBuffer.Bind();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void TRCN_CORE_NAMESPACE::Renderer::initScreen()
{
    constexpr float screenQuadVertices[] = {
        -1.f, -1.f,
        1.f, -1.f,
        -1.f, 1.f,
        1.f, -1.f,
        1.f, 1.f,
        -1.f, 1.f
    };

    _screenOpenGLBuffer.Generate();
    _screenOpenGLBuffer.BindVao();

_screenOpenGLBuffer.BoundVBOBufferData(sizeof(screenQuadVertices), screenQuadVertices, GL_STATIC_DRAW);

    attribPointer(0, 2, GL_FLOAT, 2 * sizeof(float), nullptr);
}

void TRCN_CORE_NAMESPACE::Renderer::drawHelper(float zoom, const glm::vec2& windowDimensions, const glm::vec2& cameraPos)
{

    if (_antiAliasing) _multiSampledFrameBuffer.Bind();
    else _frameBuffer.Bind();

    _openGLBuffer.BindVao();

    glDrawElements(GL_TRIANGLES, _quadIndexBuffer.size(), GL_UNSIGNED_INT, nullptr);

    _triangleOpenGLBuffer.BindVao();
    glDrawArrays(GL_TRIANGLES, 0, _triangleBuffer.size());

}
void Trinacria::DSL::Renderer::bindTextures(Shader& shader)
{
    shader.Bind();

    for (auto& element : _textures)
    {
        std::string uniformName = std::string("u_Textures[") + std::to_string(element.second) + std::string("]");

        shader.SetUniformInt(uniformName.c_str(), element.second - 1);

        element.first->Bind(element.second + GL_TEXTURE0 - 1, GL_TEXTURE_2D);
    }
}
void Trinacria::DSL::Renderer::setupViewProjection(
    Shader& shader, float zoom, const glm::vec2& windowDimensions, const glm::vec2& cameraPos)
{
    glm::mat4 viewProjection = glm::scale(glm::mat4(1.f), glm::vec3(zoom, zoom, 1.f));

    viewProjection = glm::scale(viewProjection, glm::vec3(windowDimensions.y / windowDimensions.x, 1.f, 1.f));
    viewProjection = glm::translate(viewProjection, glm::vec3(-cameraPos.x, -cameraPos.y, 0.f));

    shader.Bind();
    shader.SetUniformMat4("u_View", viewProjection);
}
void Trinacria::DSL::Renderer::setupAttributes()
{
    attribPointer(0, 2, GL_FLOAT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
    (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, Position));

    glEnableVertexAttribArray(1);

    glVertexAttribIPointer(1, 1, GL_INT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
        (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, TextureIndex));

    attribPointer(2, 2, GL_FLOAT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
        (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, TexCoords));

    attribPointer(3, 4, GL_FLOAT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
        (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, Color));

    glEnableVertexAttribArray(4);

    glVertexAttribIPointer(4, 1, GL_INT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
        (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, MaterialIndex));

    attribPointer(5, 1, GL_FLOAT,
        sizeof(TRCN_CORE_NAMESPACE::Vertex), (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, Height));

    glEnableVertexAttribArray(6);

    glVertexAttribIPointer(6, 1, GL_INT,
        sizeof(TRCN_CORE_NAMESPACE::Vertex), (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, shadowType));

    attribPointer(7, 1, GL_FLOAT, sizeof(TRCN_CORE_NAMESPACE::Vertex),
        (void*)offsetof(TRCN_CORE_NAMESPACE::Vertex, HeightFromGround));
}

void TRCN_CORE_NAMESPACE::Renderer::EndScene()
{
    _openGLBuffer.BoundVBOBufferSubData(_quadBuffer.data(), _quadBuffer.size() * sizeof(Vertex), 0);
    _openGLBuffer.BoundEBOBufferSubData(_quadIndexBuffer.data(), _quadIndexBuffer.size() * sizeof(uint32_t), 0);

    _triangleOpenGLBuffer.BoundVBOBufferSubData(_triangleBuffer.data(), _triangleBuffer.size() * sizeof(Vertex), 0);
}

void TRCN_CORE_NAMESPACE::Renderer::Draw(Shader& screenShader, const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom)
{
    bindTextures(_objectShader);
    setupViewProjection(_objectShader, zoom, windowDimensions, cameraPos);
    drawHelper(zoom, windowDimensions, cameraPos);

    Texture::ClearTextureSlots();

    HUD::Draw(windowDimensions, cameraPos, zoom);

    drawInScreen(screenShader);
}

void TRCN_CORE_NAMESPACE::Renderer::Draw(const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom)
{
    bindTextures(_objectShader);
    setupViewProjection(_objectShader, zoom, windowDimensions, cameraPos);
    drawHelper(zoom, windowDimensions, cameraPos);

    Texture::ClearTextureSlots();

    HUD::Draw(windowDimensions, cameraPos, zoom);

    drawInScreen(_screenShader);
}
void TRCN_CORE_NAMESPACE::Renderer::DrawCustom(
    Shader& screenShader)
{
    if (_antiAliasing) _multiSampledFrameBuffer.Bind();
    else _frameBuffer.Bind();

    _openGLBuffer.BindVao();

    glDrawElements(GL_TRIANGLES, _quadIndexBuffer.size(), GL_UNSIGNED_INT, nullptr);

    _triangleOpenGLBuffer.BindVao();
    glDrawArrays(GL_TRIANGLES, 0, _triangleBuffer.size());

    drawInScreen(screenShader);
}

void TRCN_CORE_NAMESPACE::Renderer::DrawCustom()
{
    if (_antiAliasing) _multiSampledFrameBuffer.Bind();
    else _frameBuffer.Bind();

    _openGLBuffer.BindVao();

    glDrawElements(GL_TRIANGLES, _quadIndexBuffer.size(), GL_UNSIGNED_INT, nullptr);

    _triangleOpenGLBuffer.BindVao();
    glDrawArrays(GL_TRIANGLES, 0, _triangleBuffer.size());

    drawInScreen(_screenShader);
}
void TRCN_CORE_NAMESPACE::Renderer::DrawShadows(const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom)
{
    // for shadows so they don't overlap

    glEnable(GL_STENCIL_TEST);

    glStencilFunc(GL_NOTEQUAL, 1, 0xff);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    glStencilMask(0xff);

    _shadowShader.Bind();

    setupViewProjection(_shadowShader, zoom, windowDimensions, cameraPos);

    _shadowShader.SetUniformFloat("u_HourInDegreesInClock", 90 * LightSystem::Hour / 12);

    bindTextures(_shadowShader);
    drawHelper(zoom, windowDimensions, cameraPos);

    Texture::ClearTextureSlots();

    glClear(GL_STENCIL_BUFFER_BIT);
    glDisable(GL_STENCIL_TEST);
    glStencilMask(0);
}

void TRCN_CORE_NAMESPACE::Renderer::FlushBuffers()
{
    _quadBuffer.clear();
    _quadIndexBuffer.clear();

    _triangleBuffer.clear();
}

void TRCN_CORE_NAMESPACE::Renderer::AddMaterial(const Material& material)
{
    if (_materialCount >= 32) return;

    _materials[_materialCount] = material;
    material.SetUniforms(_materialCount++);
}

int TRCN_CORE_NAMESPACE::Renderer::SearchMaterial(const Material& material)
{
    for (int i = 0; i < _materialCount; i++)
    {
        if (_materials[i] == material)
        {
            return i;
        }
    }

    return 0;
}

void TRCN_CORE_NAMESPACE::Renderer::OnResize(const glm::vec2& windowDimensions)
{
    _colorAttachment.BoundTexImage(GL_RGBA, GL_RGBA, windowDimensions.x, windowDimensions.y,
    GL_UNSIGNED_BYTE, nullptr, GL_LINEAR);

    if (_antiAliasing)
    {
        _multiSampledTexture.Bind(GL_TEXTURE_2D_MULTISAMPLE);
        _multiSampledTexture.MultiSampleTexImage(_samplesUsed, GL_RGBA, windowDimensions.x, windowDimensions.y);

        _rbo.BoundMultiSampleStorage(GL_STENCIL_INDEX8, windowDimensions.x, windowDimensions.y, _samplesUsed);
    }
    else
    {
        _rbo.BoundStorage(GL_STENCIL_INDEX8, windowDimensions.x, windowDimensions.y);
    }


    glViewport(0, 0, windowDimensions.x, windowDimensions.y);

    HUD::onResize(windowDimensions);
}

void TRCN_CORE_NAMESPACE::Renderer::Cleanup()
{
    _openGLBuffer.Cleanup();
    _screenOpenGLBuffer.Cleanup();
    _triangleOpenGLBuffer.Cleanup();

    glDeleteProgram(_objectShader.GetShaderProgram());


    _frameBuffer.Cleanup();
    LightSystem::Cleanup();
}

void TRCN_CORE_NAMESPACE::Renderer::attribPointer(uint32_t location, uint32_t nParameters, uint32_t parameterType,
    size_t stride, void* offsetFromOrigin)
{
    glVertexAttribPointer(location, nParameters, parameterType, GL_FALSE, stride, offsetFromOrigin);
    glEnableVertexAttribArray(location);
}

bool TRCN_CORE_NAMESPACE::Renderer::findTextureIndex(uint32_t& out, const Texture* textureToFind)
{
    for (auto& tex : _textures)
    {
        if (tex.first == textureToFind)
        {
            out = tex.second;
            return true;
        }
    }
    
    out = 0;

    return false;
}

void TRCN_CORE_NAMESPACE::Renderer::ClearColorBuffer(const glm::vec3& color)
{
    glClearColor(color.r, color.g, color.b, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void TRCN_CORE_NAMESPACE::Renderer::CreateQuad(const QuadData& quadData)
{
    if (quadData.texture != nullptr)
    {
        createQuad(-quadData.transform.Pivot, quadData.texture, glm::vec2(1.f),
                   quadData.Color, quadData.MaterialIndex, quadData.transform.GetMatrix(),
                   quadData.TexCoords, quadData.shadowType, quadData.HeightFromGround);
    }
    else if (quadData.sprite != nullptr)
    {
        createQuad(-quadData.transform.Pivot, quadData.sprite, glm::vec2(1.f),
                   quadData.Color, quadData.MaterialIndex, quadData.transform.GetMatrix(),
                   quadData.shadowType, quadData.HeightFromGround);
    }
    // using plain color
    else
    {
        createQuad(-quadData.transform.Pivot, Texture::NO_TEXTURE, glm::vec2(1.f),
                   quadData.Color, quadData.MaterialIndex, quadData.transform.GetMatrix(), quadData.TexCoords,
                   quadData.shadowType, quadData.HeightFromGround);
    }
}
void TRCN_CORE_NAMESPACE::Renderer::CreateTerrain(
    const std::vector<QuadData>& quadDatas, const std::vector<TriangleData>& triangleDatas,
    Shader& screenShader, const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom)
{
    for (const QuadData& quadData : quadDatas)
    {
        CreateQuad(quadData);
    }

    for (const TriangleData& triangleData : triangleDatas)
    {
        CreateTriangle(triangleData);
    }

    EndScene();
    Draw(screenShader, windowDimensions, cameraPos, zoom);
}

void TRCN_CORE_NAMESPACE::Renderer::CreateTerrain(
    const std::vector<QuadData>& quadDatas, const std::vector<TriangleData>& triangleDatas,
    const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom)
{
    for (const QuadData& quadData : quadDatas)
    {
        CreateQuad(quadData);
    }

    for (const TriangleData& triangleData : triangleDatas)
    {
        CreateTriangle(triangleData);
    }

    EndScene();
    Draw(windowDimensions, cameraPos, zoom);

    FlushBuffers();
}

void TRCN_CORE_NAMESPACE::QuadTexCoords::Normalize(uint32_t texWidth, uint32_t texHeight)
{
    Coord0.x = Coord0.x / texWidth;
    Coord0.y = Coord0.y / texHeight;

    Coord1.x = Coord1.x / texWidth;
    Coord1.y = Coord1.y / texHeight;

    Coord2.x = Coord2.x / texWidth;
    Coord2.y = Coord2.y / texHeight;

    Coord3.x = Coord3.x / texWidth;
    Coord3.y = Coord3.y / texHeight;
}

void TRCN_CORE_NAMESPACE::TriangleTexCoords::Normalize(uint32_t texWidth, uint32_t texHeight)
{
    Coord0.x = Coord0.x / texWidth;
    Coord0.y = Coord0.y / texHeight;

    Coord1.x = Coord1.x / texWidth;
    Coord1.y = Coord1.y / texHeight;

    Coord2.x = Coord2.x / texWidth;
    Coord2.y = Coord2.y / texHeight;
}
