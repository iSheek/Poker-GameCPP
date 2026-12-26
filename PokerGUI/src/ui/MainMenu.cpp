/**
 * @file MainMenu.cpp
 * @brief File containing definition of MainMenu class' methods
 */

#include "ui/MainMenu.h"
#include "GUIConstants.h"
#include "rendering/Framebuffer.h"
#include "utils/NickUtils.h"
#include "ui/ImGuiUtils.h"
#include <imgui.h>
#include <glm/glm.hpp>
#include <cassert>
#include <algorithm>

using namespace GUIConstants;

MenuResult MainMenu::drawMain()
{

	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(1).x, ImGuiUtils::getButtonHeightForNRows(4)};

	if (ImGui::Button(Menu::SINGLEPLAYER_BUTTON_TEXT, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::SINGLEPLAYER;
	}
	if (ImGui::Button(Menu::MULTIPLAYER_BUTTON_TEXT, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::CHOOSE_MULTIPLAYER;
	}
	if (ImGui::Button(Menu::SETTINGS_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::SETTINGS;
	}
	if (ImGui::Button(Menu::EXIT_BUTTON_TEXT, buttonSize))
	{
		return MenuResult{ .action = MenuResult::Action::EXIT };
	}
	return MenuResult();
}

MenuResult MainMenu::drawSingleplayer()
{
	ImGui::InputText(Menu::NICKNAME_LABEL, nicknameBuffer, sizeof(nicknameBuffer), ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
	ImGui::SliderInt(Menu::BOT_COUNT_LABEL, &chosenBotCount, MIN_PLAYERS - 1, MAX_PLAYERS - 1);
	ImGui::InputInt(Menu::STARTING_CHIPS_LABEL, &chosenStartingChips, 100, 1000);
	chosenStartingChips = std::clamp(chosenStartingChips, MIN_STARTING_CHIPS, MAX_STARTING_CHIPS);

	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

	if (!errorMessage.empty())
	{
		ImGui::TextColored({ 0.9f, 0.0f, 0.0f, 1.0f }, "%s", errorMessage.c_str());
	}

	if (ImGui::Button(Menu::BACK_LABEL, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::MAIN;
	}

	ImGui::SameLine();
	if (ImGui::Button(Menu::START_LABEL, buttonSize))
	{
		if (!NickUtils::isNickValid({ nicknameBuffer }))
		{
			errorMessage = NickUtils::getInvalidNickMessage();
			return MenuResult{ .action = MenuResult::Action::NONE };
		}
		GameSettings settings{};
		settings.ipAddress = "127.0.0.1";
		settings.isHost = true;
		settings.isMultiplayer = false;
		settings.nickname = nicknameBuffer;
		settings.playerCount = chosenBotCount+1;
		settings.startingChips = chosenStartingChips;
		settings.port = chosenPort;

		currentTab = MenuTab::MAIN;
		return MenuResult{
			.action = MenuResult::Action::START,
			.settings = settings
		};
	}

	return MenuResult();
}

MenuResult MainMenu::drawChooseMultiplayer()
{
	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

	if (ImGui::Button(Menu::JOIN_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::JOIN;
	}
	ImGui::SameLine();
	if (ImGui::Button(Menu::HOST_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::HOST;
	}

	if (ImGui::Button(Menu::BACK_LABEL, buttonSize))
	{
		currentTab = MenuTab::MAIN;
	}

	return MenuResult();
}

MenuResult MainMenu::drawHost()
{
	ImGui::InputText(Menu::NICKNAME_LABEL, nicknameBuffer, sizeof(nicknameBuffer), ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
	ImGui::SliderInt(Menu::PLAYER_COUNT_LABEL, &chosenPlayerCount, MIN_PLAYERS, MAX_PLAYERS);
	ImGui::InputInt(Menu::STARTING_CHIPS_LABEL, &chosenStartingChips, 100, 1000);
	ImGui::InputInt(Menu::PORT_LABEL, &chosenPort);
	chosenStartingChips = std::clamp(chosenStartingChips, MIN_STARTING_CHIPS, MAX_STARTING_CHIPS);
	
	chosenPort = std::clamp(chosenPort, MIN_PORT, MAX_PORT);

	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

	if (!errorMessage.empty())
	{
		ImGui::TextColored({ 0.9f, 0.0f, 0.0f, 1.0f }, "%s", errorMessage.c_str());
	}

	if (ImGui::Button(Menu::BACK_LABEL, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::CHOOSE_MULTIPLAYER;
	}

	ImGui::SameLine();
	if (ImGui::Button(Menu::START_LABEL, buttonSize))
	{
		if (!NickUtils::isNickValid({ nicknameBuffer }))
		{
			errorMessage = NickUtils::getInvalidNickMessage();
			return MenuResult{ .action = MenuResult::Action::NONE };
		}

		GameSettings settings{};
		settings.ipAddress = "127.0.0.1";
		settings.isHost = true;
		settings.isMultiplayer = true;
		settings.nickname = nicknameBuffer;
		settings.playerCount = chosenPlayerCount;
		settings.startingChips = chosenStartingChips;
		settings.port = chosenPort;

		currentTab = MenuTab::MAIN;
		return MenuResult{
			.action = MenuResult::Action::START,
			.settings = settings
		};
	}

	return MenuResult();
}

MenuResult MainMenu::drawJoin()
{
	ImGui::InputText(Menu::NICKNAME_LABEL, nicknameBuffer, sizeof(nicknameBuffer), ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
	ImGui::InputText(Menu::ADDRESS_LABEL, addressBuffer, sizeof(addressBuffer), ImGuiInputTextFlags_CharsNoBlank);
	ImGui::InputInt(Menu::PORT_LABEL, &chosenPort);

	chosenPort = std::clamp(chosenPort, MIN_PORT, MAX_PORT);

	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

	if (!errorMessage.empty())
	{
		ImGui::TextColored({ 0.9f, 0.0f, 0.0f, 1.0f }, "%s", errorMessage.c_str());
	}

	if (ImGui::Button(Menu::BACK_LABEL, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::CHOOSE_MULTIPLAYER;
	}

	ImGui::SameLine();

	if (ImGui::Button(Menu::START_LABEL, buttonSize))
	{
		if (!NickUtils::isNickValid({ nicknameBuffer }))
		{
			errorMessage = NickUtils::getInvalidNickMessage();
			return MenuResult{ .action = MenuResult::Action::NONE };
		}

		if (addressBuffer[0] == '\0')
		{
			errorMessage = Menu::EMPTY_ADDRESS_MESSAGE;
			return MenuResult{ .action = MenuResult::Action::NONE };
		}

		GameSettings settings{};
		settings.ipAddress = addressBuffer;
		settings.isHost = false;
		settings.isMultiplayer = true;
		settings.nickname = nicknameBuffer;
		settings.port = chosenPort;

		currentTab = MenuTab::MAIN;
		return MenuResult{
			.action = MenuResult::Action::START,
			.settings = settings
		};
	}

	return MenuResult();
}

MenuResult MainMenu::drawSettings(bool isFullscreen)
{
	MenuResult returnResult{};

	if (ImGui::Checkbox(Menu::FULLSCREEN_CHECKBOX_TEXT, &isFullscreen))
	{
		returnResult.action = MenuResult::Action::TOGGLE_FULLSCREEN;
	}

	float arrowSide{ ImGui::GetFrameHeight() }; // a square so height == width
	ImVec2 middleSize{ImGui::GetContentRegionAvail().x-(2*arrowSide) - (2*ImGui::GetStyle().ItemSpacing.x), arrowSide};

	ImGui::BeginDisabled(isFullscreen);
	ImGui::BeginDisabled(chosenResolutionMultiplier <= 1);
	if (ImGui::ArrowButton("##resLeft", ImGuiDir_Left))
	{
		chosenResolutionMultiplier -= 1;
	}
	ImGui::EndDisabled();
	ImGui::SameLine();

	std::string middleLabel{ std::to_string(chosenResolutionMultiplier * VirtualResolution::WIDTH) + "x" + std::to_string(chosenResolutionMultiplier * VirtualResolution::HEIGHT) + "##resolution"};

	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::GetStyleColorVec4(ImGuiCol_Button));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::GetStyleColorVec4(ImGuiCol_Button));
	ImGui::Button(middleLabel.c_str(), middleSize);
	ImGui::PopStyleColor(2);

	ImGui::SameLine();
	ImGui::BeginDisabled(chosenResolutionMultiplier >= MAX_RESOLUTION_MULTIPLIER);
	if (ImGui::ArrowButton("##resRight", ImGuiDir_Right))
	{
		chosenResolutionMultiplier += 1;
	}
	ImGui::EndDisabled();
	ImGui::EndDisabled();
	ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2)};

	if (ImGui::Button(Menu::BACK_LABEL, buttonSize))
	{
		errorMessage.clear();
		currentTab = MenuTab::MAIN;
	}
	
	ImGui::SameLine();
	ImGui::BeginDisabled(isFullscreen);
	if (ImGui::Button(Menu::APPLY_LABEL, buttonSize))
	{
		returnResult.action = MenuResult::Action::SET_RESOLUTION;
		returnResult.resolutionMultiplier = chosenResolutionMultiplier;
	}
	ImGui::EndDisabled();

	return returnResult;
}

MenuResult MainMenu::draw(const ViewportLayout& layout, bool isFullscreen)
{
	MenuResult result{};

	auto position{ layout.getImGuiPosition({ VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2 }) };

	ImGui::SetNextWindowPos({position.x, position.y}, ImGuiCond_Always, { 0.5f, 0.5f });
	ImGui::SetNextWindowSize({Menu::WIDTH*layout.scale, Menu::HEIGHT*layout.scale});
	ImGui::Begin("##MENU", nullptr,
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
	ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * Menu::FONT_MULTIPLIER);
	switch (currentTab)
	{
	case MainMenu::MenuTab::MAIN:
		result = drawMain();
		break;
	case MainMenu::MenuTab::SINGLEPLAYER:
		result = drawSingleplayer();
		break;
	case MainMenu::MenuTab::CHOOSE_MULTIPLAYER:
		result = drawChooseMultiplayer();
		break;
	case MainMenu::MenuTab::HOST:
		result = drawHost();
		break;
	case MainMenu::MenuTab::JOIN:
		result = drawJoin();
		break;
	case MainMenu::MenuTab::SETTINGS:
		result = drawSettings(isFullscreen);
		break;
	default:
		assert(false);
		break;
	}
	ImGui::PopFont();
	ImGui::End();


	return result;
}
