#pragma once

/**
 * @file Application.h
 * @brief File containing declaration of Application class
 */

#include "AppWindow.h"
#include "ui/ImGuiLayer.h"
#include "rendering/ResourceManager.h"
#include "rendering/SpriteRenderer.h"
#include "rendering/Framebuffer.h"
#include "EventQueue.h"
#include "app/GameSettings.h"
#include "scene/TableView.h"
#include "ui/ActionHud.h"
#include "ui/MainMenu.h"
#include "ui/PauseMenu.h"
#include <thread>

 /**
 * @brief Class managing whole application
 *
 */
class Application
{
private:
    // first AppWindow and second ImGuiLayer so when they're destroyed, ImGuiLayer will be destroyed before object managing the window
    AppWindow appWindow{};                              ///< object managing the window
    ImGuiLayer imGuiLayer{ appWindow };                 ///< object managing ImGuiLayer
    Framebuffer customFramebuffer{};                    ///< object managing custom framebuffer that puts image from virtual resolution into window's resolution

    ResourceManager resourceManager{};                  ///< object managing resources - created after ImGuiLayer since OpenGL resources has to be destroyed before context is destroyed
    SpriteRenderer spriteRenderer;                      ///< object responsible for drawing sprites, it has to be created after resourceManager since he needs existing ShaderProgram
    
    std::optional<TableView> tableView{};               ///< object representing a view of the table
    std::string localPlayerNick{};                      ///< our own's nickname

    /**
    * @brief Enum used to differentiate which screen should be shown
    */
    enum class Screen
    {
        MENU,
        GAME
    };
    Screen currentScreen{Screen::MENU};                 ///< enum for application to know which screen should be shown currently
    MainMenu mainMenu{};                                ///< object that takes care of drawing main menu
    GameSettings lastGameSettings{};                    ///< last settings used in a game (saved for restart)
    std::optional<GameEndStatus> gameEndStatus{};       ///< object with info about status of the end of the game, the end game overlay is shown when object has a value
    ActionHud actionHud{};                              ///< object that takes care of the drawing of the hud when local player takes action
    PauseMenu pauseMenu{};                              ///< object that takes care of drawing pause menu
    bool isPaused{ false };                             ///< flag that tells whether the game is paused


    EventQueue eventQueue{};                            ///< object responsible for queue of events, used in communication between rendering and receiving data
    std::optional<ActionRequestEvent> actionRequest{};  ///< space for pending request for action
    std::jthread jThread{};                             ///< separate thread

    double deltaTime{};                                 ///< time between frames so every movement will be tied to the time instead of frames
    double lastTime{};                                  ///< time of the last frame

    double pauseTime{};                                 ///< time used for pausing (e.g. for showdown when cards are shown)



    std::vector<std::string> eventLog{};

    /**
    * @brief Helper function that processes inputs
    */
    void processInput();

    /**
    * @brief Helper method that sets up a new thread for the game engine with given settings
    * @param gameSettings settings of the game
    */
    void startGame(const GameSettings& gameSettings);

    /**
    * @brief Helper method that tries to receive and event from the queue and uses visitor to properly handle it
    */
    void receiveEvent();

    /**
    * @brief Helper method that renders when current screen is in menu
    * @param layoutInfo info regarding real window's size
    */
    void renderMenu(const ViewportLayout& layoutInfo);

    /**
    * @brief Helper method that renders when current screen is in game
    * @param layoutInfo info regarding real window's size
    */
    void renderGame(const ViewportLayout& layoutInfo);

    /**
    * @brief Helper method that draws sprites from the current scene
    * @param drawDatas vector containing all sprites to be drawn
    */
    void drawScene(std::vector<SpriteDrawData>& drawDatas);

    /**
    * @brief Helper method that draws overlay for the options after the end of the game
    * @param layoutInfo info regarding real window's size
    */
    void drawEndGameOptions(const ViewportLayout& layoutInfo);

    /**
    * @brief Helper method that clears everything regarding the game (should be used before every new game and when returning to the menu), it closes game thread
    */
    void resetGame();

    /**
    * @brief Helper method that draws on screen that program waits for connection
    * @param layoutInfo info regarding real window's size
    */
    void drawWaitingForPlayers(const ViewportLayout& layoutInfo);

public:
    /**
    * @brief Main constructor of the class
    */
    Application();

    /**
    * @name Copying and moving
    * There should be only one instance of the class and fields are not copyable
    */
    ///@{
    Application(const Application& other) = delete;
    Application(Application&& other) = delete;
    Application& operator=(const Application& other) = delete;
    Application& operator=(Application&& other) = delete;
    ///@}

    // there's no custom destructor since class' fields are cleaned using RAII

    /**
    * @brief Method that starts the render loop
    */
    void startRenderLoop();
};