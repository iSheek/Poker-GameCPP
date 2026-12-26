/**
* @file PathUtils.cpp
* @brief File containing definition of PathUtils' namespace functions
*/

#include "utils/PathUtils.h"
#include <whereami.h>
#include <stdexcept>
#include <string>

std::filesystem::path PathUtils::getMainDirPath()
{
	int length = wai_getExecutablePath(NULL, 0, NULL);
	if (length < 0)
	{
		throw std::runtime_error("ERROR WITH FINDING PATH TO .EXE - NOPATH");
	}
	std::string path(length, '\0');
	int dirLength{};

	if (wai_getExecutablePath(path.data(), length, &dirLength) == -1)
	{
		throw std::runtime_error("ERROR WITH FINDING PATH TO .EXE");
	}

	path = path.substr(0, dirLength);
	std::filesystem::path realPath{ path };
	return realPath;
}
