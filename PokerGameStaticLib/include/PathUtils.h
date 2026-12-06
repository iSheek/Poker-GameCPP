#pragma once

/**
* @file PathUtils.h
* @brief File containing declaration of PathUtils' namespace
*/
#include <filesystem>


namespace PathUtils
{
	/**
	* @brief Function that returns path to the main directory (containing .exe)
	* @throws runtime_error when something went wrong with finding the path
	* @return path to the main directory
	*/
	std::filesystem::path getMainDirPath();

}