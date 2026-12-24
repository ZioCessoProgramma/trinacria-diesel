#pragma once

#include <cstdint>
#include "defs.h"

namespace TRCN_CORE_NAMESPACE
{
class RenderBufferObject
{
public:
    /**
     * @brief generates the inner openGL rbo
     */

    void Generate();

    /**
     * @brief choose what to put into the rbo
     * @param storage openGL macro in form GL_DEPTH_[N_BITS]_STENCIL[N_BITS]
     * @param width width of the buffer (should be the same as the window)
     * @param height height of the buffer (should be the same as the window)
     */

    static void Storage(uint32_t storage, uint32_t width, uint32_t height);

    /*
     * @brief choose what to put into rbo and binds the rbo
     * @param storage openGL macro in form GL_DEPTH_[N_BITS]_STENCIL[N_BITS]
     * @param width (should be the same as the window)
     * @param height (should be the same as the window)
     */

    void BoundStorage(uint32_t storage, uint32_t width, uint32_t height);

    /**
     * @brief choose what to put into the rbo
     * @param storage openGL macro in form GL_DEPTH_[N_BITS]_STENCIL[N_BITS]
     * @param width (should be the same as the window)
     * @param height (should be the same as the window)
     * @param samples the number of samples in the window texture
     */

    static void MultiSampleStorage(uint32_t storage, uint32_t width, uint32_t height, uint32_t samples);

    /*
     * @brief choose what to put into the rbo and binds the rbo
     * @param storage openGL macro in form GL_DEPTH_[N_BITS]_STENCIL[N_BITS]
     * @param width (should be the same as the window)
     * @param height (should be the same as the window)
     * @param samples the number of samples in the window texture
     */

    void BoundMultiSampleStorage(uint32_t storage, uint32_t width, uint32_t height, uint32_t samples);

    /**
     * @brief returns the inner openGL id
     * @return returns the inner openGL id
     */

    uint32_t GetId() const { return _rbo; }

    /**
     * @brief Binds the render buffer
     */

    void Bind();

    /**
     * @brief destroys the rbo
     */

    void Cleanup();


private:
    uint32_t _rbo = 0;
};
};