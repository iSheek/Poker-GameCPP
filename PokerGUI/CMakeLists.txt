file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE INC_FILES CONFIGURE_DEPENDS "include/*.h")

add_executable(PokerGUI ${SRC_FILES} ${INC_FILES})

target_include_directories(PokerGUI PRIVATE include)

find_package(Stb REQUIRED)
target_include_directories(PokerGUI PRIVATE ${Stb_INCLUDE_DIR})

find_package(glm CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

target_include_directories (PokerGUI PRIVATE third_party/)
target_sources(PokerGUI PRIVATE third_party/glad/glad.c)

target_link_libraries(PokerGUI PRIVATE PokerGameStaticLib)
target_link_libraries(PokerGUI PRIVATE OpenGL::GL)

target_link_libraries(PokerGUI PRIVATE glm::glm)
target_link_libraries(PokerGUI PRIVATE imgui::imgui)
target_link_libraries(PokerGUI PRIVATE glfw)

add_custom_command(TARGET PokerGUI POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/data" "$<TARGET_FILE_DIR:PokerGUI>/data")
add_custom_command(TARGET PokerGUI POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/res" "$<TARGET_FILE_DIR:PokerGUI>/res")

set_target_properties(PokerGUI PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)

if(WIN32)
target_sources(PokerGUI PRIVATE Resource.rc)
endif()

if(MSVC)
target_link_options(PokerGUI PRIVATE $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>)
endif()
