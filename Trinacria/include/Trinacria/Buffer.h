#pragma once

#include <cstdint>


#include "Trinacria/defs.h"

namespace TRCN_CORE_NAMESPACE
{

    /**
     * @brief a wrapper for vertex buffer object, vertex array object and element buffer object
     * @note don't worry about it, I made it so you can have maximum flexibility
     */

    class OpenGLBuffer
    {
    public:
        OpenGLBuffer() = default;
        ~OpenGLBuffer();

        /**
         * @brief Generates the objects
         * @param generateEBO should generate element buffer object
         */

        void Generate(bool generateEBO = true);

        /**
         * @brief allocates the data in a vertex buffer object
         * @param size the size of the buffer
         * @param data what to put in the buffer
         * @param usage how am I gonna use the buffer
         */

        static void VBOBufferData(uint32_t size, const void* data, uint32_t usage);

        /**
         * @brief allocates the data in an element buffer object
         * @param size the size of the buffer
         * @param data what to put in the buffer
         * @param usage how am I gonna use the buffer
         */

        static void EBOBufferData(uint32_t size, const void* data, uint32_t usage);


        /**
         * @brief allocates the data in a vertex buffer object and binds it
         * @param size the size of the buffer
         * @param data what to put in the buffer
         * @param usage how am I gonna use the buffer
         */

        void BoundVBOBufferData(uint32_t size, const void* data, uint32_t usage) const;

        /**
         * @brief allocates the data in an element buffer object and binds it
         * @param size the size of the buffer
         * @param data what to put in the buffer
         * @param usage how am I gonna use the buffer
         */

        void BoundEBOBufferData(uint32_t size, const void* data, uint32_t usage) const;

        /**
         * @brief changes an already allocated vertex buffer
         * @param data what to put
         * @param size how long is the data (in bytes)
         * @param offset specifies the offset into the buffer object's data store where data replacement will begin (in bytes)
         */

        static void VBOBufferSubData(const void* data, uint32_t size, long long int offset);

        /**
         * @brief changes an already allocated vertex buffer and binds the vertex buffer object
         * @param data what to put
         * @param size how long is the data (in bytes)
         * @param offset specifies the offset into the buffer object's data store where data replacement will begin (in bytes)
         */

        void BoundVBOBufferSubData(const void* data, uint32_t size, long long int offset);

         /**
         * @brief changes an already allocated element buffer
         * @param data what to put
         * @param size how long is the data (in bytes)
         * @param offset specifies the offset into the buffer object's data store where data replacement will begin (in bytes)
         */

        static void EBOBufferSubData(const void* data, uint32_t size, long long int offset);

        /**
         * @brief changes an already allocated element buffer and binds the element buffer object
         * @param data what to put
         * @param size how long is the data (in bytes)
         * @param offset specifies the offset into the buffer object's data store where data replacement will begin (in bytes)
         */

        void BoundEBOBufferSubData(const void* data, uint32_t size, long long int offset);

        /**
         * @brief Cleans up all of the objects
         */

        void Cleanup();

        /**
         * @brief binds vertex array object, vertex buffer object and element buffer object
         * @note if the element buffer object is not set it won't unbind it
         */

        void BindAll() const;

        /**
         * @brief binds the vertex array object
         */

        void BindVao() const;

    private:

        uint32_t _vbo = 0;
        uint32_t _vao = 0;
        uint32_t _ebo = 0;
    };
}