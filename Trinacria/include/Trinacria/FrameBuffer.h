#pragma once

#include <cstdint>

#include "RenderBufferObject.h"
#include "defs.h"

namespace TRCN_CORE_NAMESPACE
{
	/**
	 * @brief class representing a framebuffer
	 */

	class FrameBuffer
	{
	public:
		/**
		 * @brief deletes the framebuffer
		 * @note to call at the end of the application
		 */

		void Cleanup();

		/**
		 * @brief generates the framebuffer
		 * @note use it only once before doing any operation
		 */

		void GenFrameBuffer();

		/**
		 * @brief binds the framebuffer
		 */

		void Bind() const;

		/**
		 * @brief binds the framebuffer and attaches a texture to it
		 * @param attachment the attachment point to attach the texture to
		 * @param textureType the type of texture to attach
		 * @param textureId the openGL id of the texture to attach
		 */

		void BindAttachTexture(uint32_t attachment, uint32_t textureType, uint32_t textureId) const;

	    /**
	     * @brief attaches a render buffer object to a frame buffer
	     * @param attachment openGL macro to say which buffers to attach
	     * @param renderBufferObject the render buffer object id
	     */

	    static void AttachRenderBuffer(uint32_t attachment, uint32_t renderBufferObject);

	    /**
         * @brief attaches a render buffer object to a frame buffer and binds the framebuffer
         * @param attachment openGL macro to say which buffers to attach
         * @param renderBufferObject the render buffer object id
         */

	    void BoundAttachRenderBuffer(uint32_t attachment, uint32_t renderBufferObject);

        /**
	     *
	     * @return the openGL id of the framebuffer
	     */

        uint32_t GetId() const { return _frameBufferId; }

	private:
		uint32_t _frameBufferId = 0;
	};
}