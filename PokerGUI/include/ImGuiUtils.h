#pragma once
/**
* @file ImGuiUtils.h
* @brief File that contains ImGuiUtils namespace functions
*/

#include <imgui.h>
#include <cassert>

/**
* @brief Namespace with helper functions regarding ImGui
*/
namespace ImGuiUtils
{
	/**
	* @brief Helper function that gives button size for N buttons in line
	* @pre There has to already be ImGui::Begin() called before using this function
	* @param n number of buttons in one line
	* @return ImVec2 with button size
	*/
	inline ImVec2 getButtonSizeForNButtons(int n)
	{
		assert(n > 0);
		return { (ImGui::GetContentRegionAvail().x - (n-1) * ImGui::GetStyle().ItemSpacing.x) / n, 0 };
	}

	/**
	* @brief Helper function that gives button's height for N buttons in rows
	* @pre There has to already be ImGui::Begin() called before using this function
	* @param n number of rows
	* @return button height
	*/
	inline float getButtonHeightForNRows(int n)
	{
		assert(n > 0);
		return (ImGui::GetContentRegionAvail().y - (n - 1) * ImGui::GetStyle().ItemSpacing.y) / n;
	}
}