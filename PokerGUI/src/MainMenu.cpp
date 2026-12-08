/**
 * @file MainMenu.cpp
 * @brief File containing definition of MainMenu class' methods
 */

#include "MainMenu.h"
#include "GUIConstants.h"
#include "Framebuffer.h"
#include "NickUtils.h"
#include <imgui.h>
#include <glm/glm.hpp>
#include <cassert>
#include <algorithm>

using namespace GUIConstants;

MenuResult MainMenu::drawMain()
{

	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x, 0 };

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
	ImGui::BeginDisabled();
	if (ImGui::Button(Menu::SETTINGS_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::SETTINGS;
	}
	ImGui::EndDisabled();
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

	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x/2, 0 };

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
	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x / 2, 0 };

	ImGui::BeginDisabled();
	if (ImGui::Button(Menu::JOIN_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::JOIN;
	}
	ImGui::SameLine();
	if (ImGui::Button(Menu::HOST_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::HOST;
	}
	ImGui::EndDisabled();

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

	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x / 2, 0 };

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

	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x / 2, 0 };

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

MenuResult MainMenu::drawSettings()
{
	return MenuResult();
}

MenuResult MainMenu::draw(const ViewportLayout& layout)
{
	MenuResult result{};

	auto position{ layout.getImGuiPosition({ VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2 }) };

	ImGui::SetNextWindowPos({position.x, position.y}, ImGuiCond_Always, { 0.5f, 0.5f });
	ImGui::SetNextWindowSize({Menu::WIDTH*layout.scale, Menu::HEIGHT*layout.scale});
	ImGui::Begin("##MENU", nullptr,
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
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
		result = drawSettings();
		break;
	default:
		assert(false);
		break;
	}
	ImGui::End();


	return result;
}
