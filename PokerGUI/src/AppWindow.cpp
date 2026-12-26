/**
 * @file AppWindow.cpp
 * @brief File containing definition of AppWindow class' functions
 */

#include "AppWindow.h"
#include "GUIConstants.h"
#include "utils/PathUtils.h"

#include <stb_image.h>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <memory>
#include <vector>
#include <iostream>

namespace
{
    auto deleteLambda = [](unsigned char* image) {stbi_image_free(image); };
    using imageDeleter = decltype(deleteLambda);    
}

/**
* @brief Custom function for error callback from GLFW
*/
static void glfwErrorCallback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}


void AppWindow::initGLFW()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwSetErrorCallback(glfwErrorCallback);
    if (glfwInit() == GLFW_FALSE)
    {
        throw std::runtime_error("GLFW NOT INITIALIZED");
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    using namespace GUIConstants::WindowSettings;
    // glfw window creation
    // --------------------
    window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, WINDOW_NAME, NULL, NULL);
    if (window == NULL)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    setWindowIcon();

    glfwGetMonitorContentScale(glfwGetPrimaryMonitor(), &mainScale, NULL);
}

void AppWindow::initGLAD()
{
    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }
}

void AppWindow::setFullscreen()
{
    glfwGetWindowPos(window, &xyWindowPos.x, &xyWindowPos.y);
    glfwGetWindowSize(window, &windowSize.x, &windowSize.y);
    auto monitor = glfwGetPrimaryMonitor();
    auto monitorMode = glfwGetVideoMode(monitor);
    assert(monitorMode != nullptr);
    glfwSetWindowMonitor(window, monitor, 0, 0, monitorMode->width, monitorMode->height, monitorMode->refreshRate);
}

void AppWindow::goWindowed()
{
    glfwSetWindowMonitor(window, nullptr, xyWindowPos.x, xyWindowPos.y, windowSize.x, windowSize.y, 0);
}

void AppWindow::setWindowIcon()
{
    std::vector<std::unique_ptr<unsigned char, imageDeleter>> iconPointers{};
    std::vector<GLFWimage> glfwImages{};
    stbi_set_flip_vertically_on_load(false);

    for (const auto& fileName : GUIConstants::FileNames::ICON_FILES_NAMES )
    {
        std::filesystem::path path{ PathUtils::getMainDirPath() / GUIConstants::FolderNames::RESOURCES_FOLDER_NAME / fileName};
        int width{};
        int height{};
        int nrChannels{};

        std::unique_ptr<unsigned char, imageDeleter> iconPointer{stbi_load(path.string().c_str(), &width, &height, &nrChannels, STBI_rgb_alpha)};
        if (iconPointer == nullptr)
        {
            std::cerr << "ERROR ICON MISSING! " << path.string() << '\n';
            continue;
        }
        GLFWimage image{ width, height, iconPointer.get() };
        glfwImages.push_back(image);
        iconPointers.push_back(std::move(iconPointer));    
    }
    stbi_set_flip_vertically_on_load(true);

    if (glfwImages.size() == 0) return;
    glfwSetWindowIcon(window, static_cast<int>(glfwImages.size()), glfwImages.data());
}

void AppWindow::setWindowSize(int width, int height)
{
    if (getIsFullScreen())
    {
        goWindowed();
    }
    glfwSetWindowSize(window, width, height);
    windowSize = { width, height };
}
