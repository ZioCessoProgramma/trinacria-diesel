#pragma once

#include <glm/glm.hpp>
#include "Texture.h"
#include <vector>

#include "Buffer.h"
#include "GLFW/glfw3.h"
#include "Materials.h"
#include "RenderBufferObject.h"
#include "Shader.h"
#include "Transform.h"
#include "Trinacria/FrameBuffer.h"
#include "log.h"

namespace TRCN_CORE_NAMESPACE
{

    /**
    * @brief what technique to use to draw shadows
    */

    enum ShadowType : int
    {
        /**
         * @brief don't draw shadows
         */

        None = 0,

        /**
         * @brief draw shadows as if the object has his feet on the ground and is standing over it
         */

        AngleFromGround = 1,

        /**
         * @brief draw shadows as if the quad is floating over the ground
         */

        Blob = 2
    };

	/**
	 * @brief struct representing the tex coordinates of a quad
	 * @note the coordinates should be used by absolute value in 0 to width range for x and 0 to height range for y
	 */

	struct QuadTexCoords
	{
		/**
		 * @brief coordinates for the first vertex
		 */

		glm::vec2 Coord0;

		/**
		 * @brief coordinates for the second vertex
		*/
		glm::vec2 Coord1;

		/**
		 * @brief coordinates for the third vertex
		*/
		glm::vec2 Coord2;

		/**
		 * @brief coordinates for the fourth vertex
		*/
		glm::vec2 Coord3;

		QuadTexCoords(float f) : Coord0(f), Coord1(f), Coord2(f), Coord3(f) { }

		QuadTexCoords(const glm::vec2& coord0, const glm::vec2& coord1, const glm::vec2& coord2, const glm::vec2& coord3) :
			Coord0(coord0), Coord1(coord1), Coord2(coord2), Coord3(coord3) { }

		/**
		 * @brief normalize the coordinates in device coordinates 0 to 1
		 * @param texWidth texture's width
		 * @param texHeight texture's height
		 */

		void Normalize(uint32_t texWidth, uint32_t texHeight);
	};

	/**
	 * @brief struct representing the tex coordinates of a triangle
	 * @note the coordinates should be used by absolute value in 0 to width range for x and 0 to height range for y
	 */
	struct TriangleTexCoords
	{
		/**
		 * @brief coordinates for the first vertex
		 */

		glm::vec2 Coord0;

		/**
		 * @brief coordinates for the second vertex
		*/
		glm::vec2 Coord1;

		/**
		 * @brief coordinates for the third vertex
		 */
		glm::vec2 Coord2;

		TriangleTexCoords(float f) : Coord0(f), Coord1(f), Coord2(f) { }

		TriangleTexCoords(const glm::vec2& coord0, const glm::vec2& coord1, const glm::vec2& coord2) :
			Coord0(coord0), Coord1(coord1), Coord2(coord2) { }

		/**
		 * @brief normalize in device coordinates [0->1] [0->1]
		 * @param texWidth texture's width
		 * @param texHeight texture's height
		 */
		void Normalize(uint32_t texWidth, uint32_t texHeight);
	};

	/**
	 * @brief a struct representing the data per openGL vertex
	 */
	struct Vertex
	{
		glm::vec2 Position;
		int TextureIndex;
		glm::vec2 TexCoords;
		glm::vec4 Color;
		int MaterialIndex;
	    float Height;
	    ShadowType shadowType;
	    float HeightFromGround;

		Vertex(const glm::vec2& pos, float textureIndex, const glm::vec2& texCoords,
		    const glm::vec4& color, int materialIndex, float height, ShadowType shadowType, float heightFromGround)
		: Position(pos), TextureIndex(textureIndex), TexCoords(texCoords), Color(color),
	    MaterialIndex(materialIndex), Height(height), shadowType(shadowType), HeightFromGround(heightFromGround) { }
	};

	/**
	 * @brief Describes the orientation of a triangle
	 */

	enum class TriangleOrientation
	{
		Orientation_RIGHT, Orientation_LEFT
	};

	/**
	 * @brief a static class deals with all the opengl and calculations
	 */
	class Renderer
	{
	public:
		/**
		 * @brief a function that initializes the renderer
		 * @param windowDimensions window dimensions
		 * @param window glfw window
		 * @param antiAliasing anti aliasing enabled if true, disabled if false
		 */
		static void Init(const glm::vec2& windowDimensions, GLFWwindow* window, bool antiAliasing = false);

	    static GLFWwindow* CreateWindow(const glm::vec2& windowDimensions, const std::string& title);

        /**
         * @brief a function that loads the default set of shaders
         */

        static void LoadDefaultShaders();

		/**
		 * @brief clears the color buffer
		 * @note to call at the start of the frame
		 * @param color the color to put in the background
		 */

		static void ClearColorBuffer(const glm::vec3& color = { 0.1f, 0.1f, 0.1f });

		/**
		 * @brief it queues a quad to be drawn
		 * @param quadData data to create a quad
		 */

		static void CreateQuad(const struct QuadData& quadData);

	    /*
	     * @brief creates a terrain, the difference with a normal quad is that the terrain doesn't have shadows and it's drawn before them
	     * @param quadDatas the quad datas of the terrain
	     * @param triangleDatas the triangles of the terrain
	     * @param screenShader the shader used to process the final texture
         * @param windowDimensions the dimensions of the window
         * @param cameraPos the position of the viewer or camera
         * @param zoom zoom (acts as a factor)
	     */

	    static void CreateTerrain(const std::vector<QuadData>& quadDatas, const std::vector<struct TriangleData>& triangleDatas,
	        Shader& screenShader, const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom);



	    /*
         * @brief creates a terrain, the difference with a normal quad is that the terrain doesn't have shadows and it's drawn before them
         * @param quadDatas the quad datas of the terrain
         * @param triangleDatas the triangles of the terrain
         * @param windowDimensions the dimensions of the window
         * @param cameraPos the position of the viewer or camera
         * @param zoom zoom (acts as a factor)
         */

	    static void CreateTerrain(const std::vector<QuadData>& quadDatas, const std::vector<TriangleData>& triangleDatas,
	     const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom);

		/**
		 * @brief it queues a triangle to be drawn
		 * @param triangleData data to create a triangle
		 */

		static void CreateTriangle(const struct TriangleData& triangleData);

		/**
		 * @brief deals with openGL buffers
		 * @note to call when you finished the scene
		 */

		static void EndScene();

		/**
		 * @brief the function that draws all the quads and triangles queued
		 * @param screenShader the shader used to process the final texture
         * @param windowDimensions the dimensions of the window
         * @param cameraPos the position of the viewer or camera
         * @param zoom zoom (acts as a factor)
		 */

		static void Draw(Shader& screenShader, const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom);

	    /**
         * @brief the function that draws all the quads and triangles queued
         * @param windowDimensions the dimensions of the window
         * @param cameraPos the position of the viewer or camera
         * @param zoom zoom
         */

	    static void Draw(const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom);

	    /**
         * @brief the function that draws all the quads and triangles queued without binding any shader
         * @param screenShader the shader used to process the final texture
         */

	    static void DrawCustom(Shader& screenShader);

	    /**
         * @brief the function that draws all the quads and triangles queued without binding any shader
         */

	    static void DrawCustom();

	    /**
         * @brief the function that draws all the quads and triangles queued
         * @param windowDimensions the dimensions of the window
         * @param cameraPos the position of the viewer or camera
         * @param zoom zoom (acts as a factor)
         */

	    static void DrawShadows(const glm::vec2& windowDimensions, const glm::vec2& cameraPos, float zoom);

		/**
		 * @brief the function that delete all the openGL objects
		 * @note to call at the end of the application
		 */
		static void Cleanup();

		/**
		 * @brief the function that clears all buffers
		 * @note to call at the end of the frame after EndScene()
		 */
		static void FlushBuffers();

		/**
		 * @brief a function that adds a material to be used in the scene
		 * @param material the material to add to the scene
		 */

		static void AddMaterial(const Material& material);

		/**
		 * @brief a function that searches the material
		 * @param material the material to search
		 * @return the index of the material
		 */

		static int SearchMaterial(const Material& material);

		/**
		 * @brief a function that deals with the resizing
		 * @note to call when the window resizes
		 * @param windowDimensions the new window dimensions
		 */

		static void OnResize(const glm::vec2& windowDimensions);

        /**
	     * @brief return the shadow shader program. You don't need to touch, touch it only if you know what you're doing
	     * @return the shadow shader program
	     */

        static Shader& GetShadowShader() { return _shadowShader; }

	    /**
         * @brief return the screen shader program. You don't need to touch, touch it only if you know what you're doing
         * @return the screen shader program
         */

	    static Shader& GetScreenShader() { return _screenShader; }

	    /**
         * @brief return the object shader program. You don't need to touch, touch it only if you know what you're doing
         * @return the object shader program
         */

	    static Shader& GetObjectShader() { return _objectShader; };

		/**
		 * @brief the shader's <<manager>>
		 */
	    

		static constexpr size_t MaxQuads = 1000;
		static constexpr size_t MaxQuadVertices = MaxQuads * 4;
		static constexpr size_t MaxQuadIndices = MaxQuads * 6;

		static constexpr size_t MaxTriangles = 1000;
		static constexpr size_t MaxTrianglesVertices = MaxTriangles * 3;

	private:
		inline static std::vector<Vertex> _quadBuffer;
		inline static std::vector<uint32_t> _quadIndexBuffer;

		inline static std::vector<Vertex> _triangleBuffer;

	    inline static OpenGLBuffer _openGLBuffer;
	    inline static OpenGLBuffer _triangleOpenGLBuffer;

		inline static std::vector<std::pair<Texture*, uint32_t>> _textures;

		static std::array<Material, 32> _materials;
		inline static int _materialCount;

		inline static FrameBuffer _frameBuffer;
		inline static Texture _colorAttachment;
	    inline static RenderBufferObject _rbo;

	    inline static OpenGLBuffer _screenOpenGLBuffer;

	    inline static Shader _screenShader;

	    inline bool static _antiAliasing;

	    inline static Texture _multiSampledTexture;
	    inline static FrameBuffer _multiSampledFrameBuffer;

	    inline static uint32_t _samplesUsed;

	    inline static Shader _shadowShader;

	    inline static Shader _objectShader;


		static void attribPointer(uint32_t location, uint32_t nParameters, uint32_t parameterType,
			size_t stride, void* offsetFromOrigin);

		static bool findTextureIndex(uint32_t& out, const Texture* textureToFind);

		static void createQuad(
            const glm::vec2& position,
            Texture* texture = nullptr,
            const glm::vec2& size = glm::vec2(0.5f),
            const glm::vec4& color = glm::vec4(1.f),
            int materialIndex = 0,
            const glm::mat4& transform = glm::mat4(1.0f),
            const QuadTexCoords& texCoords =
                QuadTexCoords(glm::vec2(0.f), glm::vec2(1.f, 0.f), glm::vec2(1.f), glm::vec2(0.f, 1.f)),
            ShadowType shadowType = AngleFromGround,
            float heightFromGround = 0);

		static void createQuad(
            const glm::vec2& position,
            class Sprite* sprite,
            const glm::vec2& size = glm::vec2(0.5f),
            const glm::vec4& color = glm::vec4(1.f),
            int materialIndex = 0,
            const glm::mat4& transform = glm::mat4(1.f),
            ShadowType shadowType = AngleFromGround,
            float heightFromGround = 0);


		// Triangle

		static void createTriangle(
            const glm::vec2& position,
            Texture* texture = nullptr,
            TriangleOrientation orientation = TriangleOrientation::Orientation_RIGHT,
            const glm::vec2& size = glm::vec2(0.5f),
            const glm::vec4& color = glm::vec4(1.f),
            int materialIndex = 0,
            const glm::mat4& transform = glm::mat4(1.f),
            const TriangleTexCoords& texCoords =
                TriangleTexCoords(glm::vec2(0.f), glm::vec2(1.f, 0.f), glm::vec2(0.f, 1.f)),
            ShadowType shadowType = AngleFromGround,
            float heightFromGround = 0);

		static void createTriangle(
            const glm::vec2& position,
            Sprite* sprite,
            TriangleOrientation orientation = TriangleOrientation::Orientation_RIGHT,
            const glm::vec2& size = glm::vec2(0.5f),
            const glm::vec4& color = glm::vec4(1.f),
            int materialIndex = 0,
            const glm::mat4& transform = glm::mat4(1.f),
            ShadowType shadowType = AngleFromGround,
            float heightFromGround = 0);

		static void drawInScreen(Shader& screenShader);
	    static void initScreen();

        static void drawHelper(float zoom, const glm::vec2& windowDimensions, const glm::vec2& cameraPos);

	    static void bindTextures(Shader& shader);
	    static void setupViewProjection(Shader& shader, float zoom, const glm::vec2& windowDimensions, const glm::vec2& cameraPos);
	    static void setupAttributes();
	};

}
