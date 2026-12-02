#include "Trinacria/Buffer.h"
#include <glad/glad.h>

Trinacria::DSL::OpenGLBuffer::~OpenGLBuffer()
{
    Cleanup();
}
void Trinacria::DSL::OpenGLBuffer::Generate(bool generateEBO)
{
    glGenVertexArrays(1, &_vao);
    glGenBuffers(1, &_vbo);

    if (generateEBO)
    {
        glGenBuffers(1, &_ebo);
    }
}
void Trinacria::DSL::OpenGLBuffer::VBOBufferData(uint32_t size, const void* data, uint32_t usage)
{
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}
void Trinacria::DSL::OpenGLBuffer::EBOBufferData(uint32_t size, const void* data, uint32_t usage)
{
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, usage);
}
void Trinacria::DSL::OpenGLBuffer::BoundVBOBufferData(uint32_t size, const void* data, uint32_t usage) const
{
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    VBOBufferData(size, data, usage);
}
void Trinacria::DSL::OpenGLBuffer::BoundEBOBufferData(uint32_t size, const void* data, uint32_t usage) const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
    EBOBufferData(size, data, usage);
}
void Trinacria::DSL::OpenGLBuffer::VBOBufferSubData(const void* data, uint32_t size, long long int offset)
{
    glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
}
void Trinacria::DSL::OpenGLBuffer::BoundVBOBufferSubData(const void* data, uint32_t size, long long int offset)
{
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    VBOBufferSubData(data, size, offset);
}
void Trinacria::DSL::OpenGLBuffer::EBOBufferSubData(const void* data, uint32_t size, long long int offset)
{
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset, size, data);
}
void Trinacria::DSL::OpenGLBuffer::BoundEBOBufferSubData(const void* data, uint32_t size, long long int offset)
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
    EBOBufferSubData(data, size, offset);
}
void Trinacria::DSL::OpenGLBuffer::Cleanup()
{
    glDeleteVertexArrays(1, &_vao);
    glDeleteBuffers(1, &_vbo);

    if (_ebo != 0)
    {
        glDeleteBuffers(1, &_ebo);
    }
}
void Trinacria::DSL::OpenGLBuffer::BindAll() const
{
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);

    if (_ebo != 0)
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
    }
}
void Trinacria::DSL::OpenGLBuffer::BindVao() const
{
    glBindVertexArray(_vao);
}
