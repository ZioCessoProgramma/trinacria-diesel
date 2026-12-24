#include "Trinacria/RenderBufferObject.h"

#include "Trinacria/defs.h"
#include "glad/glad.h"

void TRCN_CORE_NAMESPACE::RenderBufferObject::Generate()
{
    glGenRenderbuffers(1, &_rbo);
}
void Trinacria::DSL::RenderBufferObject::Storage(uint32_t storage, uint32_t width, uint32_t height)
{
    glRenderbufferStorage(GL_RENDERBUFFER, storage, width, height);
}
void Trinacria::DSL::RenderBufferObject::BoundStorage(uint32_t storage, uint32_t width, uint32_t height)
{
    Bind();
    Storage(storage, width, height);
}
void Trinacria::DSL::RenderBufferObject::MultiSampleStorage( uint32_t storage, uint32_t width, uint32_t height, uint32_t samples)
{
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, storage, width, height);
}
void Trinacria::DSL::RenderBufferObject::BoundMultiSampleStorage(
    uint32_t storage, uint32_t width, uint32_t height, uint32_t samples)
{
    Bind();
    MultiSampleStorage(storage, width, height, samples);
}
void Trinacria::DSL::RenderBufferObject::Bind()
{
    glBindRenderbuffer(GL_RENDERBUFFER, _rbo);
}
void Trinacria::DSL::RenderBufferObject::Cleanup()
{
    glDeleteRenderbuffers(1, &_rbo);
}
