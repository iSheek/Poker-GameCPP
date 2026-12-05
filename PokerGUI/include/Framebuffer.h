#pragma once

/**
 * @file Framebuffer.h
 * @brief File containing declaration of Framebuffer class
 */

#include <glm/glm.hpp>

/**
* @brief Struct containing info used for screen casting from virtual dimensions to window's dimensions
*/
struct ViewportLayout
{
	int scale{};							///< scale used for scaling virtual dimensions pixels
	glm::ivec2 letterBoxOffset{};			///< offset used for putting an virtual dimensions into bigger window (in OpenGL y starts from the bottom)
	glm::ivec2 windowSize{};				///< window size (x for width, y for height)

	/**
	* @brief Helper function that returns position used for ImGui
	* @param virtualPosition original position from the virtual dimensions
	* @return vec2 containing real positions for the ImGui (y starts from the top)
	*/
	glm::vec2 getImGuiPosition(glm::vec2 virtualPosition) const
	{
		float dstX{ virtualPosition.x * scale };
		float dstY{ virtualPosition.y * scale };

		return glm::vec2(dstX + letterBoxOffset.x, windowSize.y-(dstY + letterBoxOffset.y));
	}
};


/**
* @brief Class responsible for creating, allowing framebuffer to be drawn into virtual resolution and drawing it into window's resolution
*/
class Framebuffer {
private:
	unsigned int FBO{};					///< id of the framebuffer object
	unsigned int textureId{};			///< id of the texture that saves pixels of the original scene

public:
	/**
	* @brief Main constructor of the class
	* @throws std::runtime_error when framebuffer's status isn't complete when it should
	* @pre There has to be existing OpenGL context
	* @details It generates framebuffer object, texture, and sets up the parameters
	*/
	Framebuffer();


	/**
	* @name Copying and moving
	* Class is the sole owner of the resources and copying would cause double remove
	*/
	///@{
	Framebuffer(const Framebuffer& other) = delete;
	Framebuffer(Framebuffer&& other) = delete;
	Framebuffer& operator=(const Framebuffer& other) = delete;
	Framebuffer& operator=(Framebuffer&& other) = delete;
	///@}

	/**
	* @brief Custom destructor
	* @details It deletes framebuffer object and texture
	*/
	~Framebuffer();

	/**
	* @brief Binds the framebuffer from this class and clears color buffer bit using poker table color
	* @details It sets up viewport to virtual resolution and from now on every draw call is made into this framebuffer
	*/
	void drawToFramebuffer();

	/**
	* @brief Shows rendered objects from virtual resolution scaled to window's resolution
	* @details The image is centered and the image is scaled to the biggest integer multiple that fits in the window, 
	* if the window size isn't proper multiple then there will be black bars, this method has to be called after drawing the scene but before rendering ImGui
	* @param layout struct containing all info used in projecting from virtual dimension to the window's dimension
	*/
	void showInWindow(const ViewportLayout& layout);

	/**
	* @brief Method that calculates and returns a struct containing data used for projecting the virtual dimension into window's dimension
	* @param windowWidth width of the window
	* @param windowHeight height of the window
	* @return ViewportLayout object containing info used for projecting dimensions
	*/
	ViewportLayout computeViewportLayout(int windowWidth, int windowHeight) const;
};