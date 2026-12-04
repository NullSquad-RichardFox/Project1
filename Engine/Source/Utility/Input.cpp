#include "pch.h"
#include "Input.h"
#include "Core/Application.h"
#include "Core/Window.h"

#include "GLFW/glfw3.h"


void InputSubsystem::OnUpdate(float deltaTime)
{
	for (const auto& [key, id] : PressedKeys)
	{
		for (const auto& [priority, mappings] : BoundMappings)
		{
			bool bInputConsumed = false;
			for (const auto& mapping : mappings)
				mapping.second.ProcessInputEvent(key, FModifierKeys(), ETriggerEvent::Repeated, bInputConsumed);

			if (bInputConsumed) break;
		}
	}
}

void InputSubsystem::KeyTriggered(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent)
{
	if (((uint8)triggerEvent & (uint8)ETriggerEvent::Pressed) == (uint8)ETriggerEvent::Pressed)
	{
		FUUID id;
		PressedKeys[key] = id;
	}
	else if (((uint8)triggerEvent & (uint8)ETriggerEvent::Released) == (uint8)ETriggerEvent::Released)
	{
		auto it = PressedKeys.find(key);
		ASSERT(it != PressedKeys.end(), "Key was not registered as pressed before releasing!");

		if (it == PressedKeys.end()) return;

		PressedKeys.erase(it);
	}
	else return;

	// Trigger Events
	for (const auto& [priority, mappings] : BoundMappings)
	{
		bool bInputConsumed = false;
		for (const auto& mapping : mappings)
			mapping.second.ProcessInputEvent(key, FModifierKeys(), triggerEvent, bInputConsumed);

		if (bInputConsumed) break;
	}
}

void InputSubsystem::MouseMoved(float xpos, float ypos)
{
	MouseOffsetX = xpos - MousePosX;
	MouseOffsetY = ypos - MousePosY;

	MousePosX = xpos;
	MousePosY = ypos;

	for (const auto& [priority, mappings] : BoundMappings)
	{
		bool bInputConsumed = false;
		for (const auto& mapping : mappings)
			mapping.second.ProcessMouseMovement(MouseOffsetX, MouseOffsetY, bInputConsumed);

		if (bInputConsumed) break;
	}
}

FUUID InputSubsystem::AddInputMapping(const FInputMapping& mapping, uint32 priority)
{
	FUUID id;
	BoundMappings[priority][id] = mapping;
	return id;
}

void InputSubsystem::RemoveInputMapping(FUUID mappingID)
{
	for (auto& [priority, mappings] : BoundMappings)
	{
		auto it = mappings.find(mappingID);
		if (it == mappings.end()) continue;

		mappings.erase(mappingID);
		return;
	}
}

glm::vec2 InputSubsystem::GetMousePosition()
{
	GLFWwindow* window = static_cast<GLFWwindow*>(Application::GetWindow()->GetWindowHandle());
	double xPos, yPos;
	glfwGetCursorPos(window, &xPos, &yPos);

	glm::vec2 mousePos = glm::vec2((float)xPos / Application::GetWindow()->GetWidth(), 1.f - (float)yPos / Application::GetWindow()->GetHeight()) * glm::vec2(1920.f, 1080.f);
	return mousePos;
}

float InputSubsystem::GetMousePositionX()
{
	GLFWwindow* window = static_cast<GLFWwindow*>(Application::GetWindow()->GetWindowHandle());
	double xPos, yPos;
	glfwGetCursorPos(window, &xPos, &yPos);

	return (float)xPos / Application::GetWindow()->GetWidth() * 1920.f;
}

float InputSubsystem::GetMousePositionY()
{
	GLFWwindow* window = static_cast<GLFWwindow*>(Application::GetWindow()->GetWindowHandle());
	double xPos, yPos;
	glfwGetCursorPos(window, &xPos, &yPos);

	return (1.f - (float)yPos / Application::GetWindow()->GetHeight()) * 1080.f;
}

void FInputMapping::ProcessInputEvent(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent, bool& outConsumeInput) const
{
	auto it = BoundActions.find(key);
	if (it == BoundActions.end()) return;

	for (const FBindingData& data : it->second)
	{
		// Check if all conditions are met
		if (((uint8)triggerEvent & data.TriggerEvent) != (uint8)triggerEvent) continue;
		if ((data.ModKeys & modKeys) != data.ModKeys) continue;

		if (data.bConsumeInput)	outConsumeInput = true;

		// Call function
		data.FunctionCallback();
	}
}

void FInputMapping::ProcessMouseMovement(float xoffset, float yoffset, bool& outConsumeInput) const
{
	for (const auto& [bConsumeInput, callback] : BoundAxes)
	{
		if (bConsumeInput) outConsumeInput = true;

		callback(xoffset, yoffset);
	}
}

void FInputMapping::BindAction(ActionCallback callback, Keys::EKeyType key, uint8 triggerEvent, FModifierKeys modKeys, bool bConsumeInput)
{
	FBindingData data;
	data.KeyType = key;
	data.ModKeys = modKeys;
	data.TriggerEvent = triggerEvent;
	data.bConsumeInput = bConsumeInput;
	data.FunctionCallback = callback;

	BoundActions[key].push_back(data);
}

void FInputMapping::BindMousePosition(AxisCallback callback, bool bConsumeInput)
{
	BoundAxes.push_back({ bConsumeInput, callback });
}
