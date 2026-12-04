#pragma once

#include "Utility/Event.h"
#include "Utility/Input.h"


DECLARE_EVENT_DELEGATE(WindowCloseEvent);
DECLARE_EVENT_DELEGATE_TwoRets(WindowResizeEvent, int32, int32);

struct GLFWwindow;

class Window
{
public:
	Window();
	~Window();

	void OnUpdate(float deltaTime);

	inline void* GetWindowHandle() const { return (void*)WindowHandle; }
	int32 GetWidth() const { return WindowWidth; }
	int32 GetHeight() const { return WindowHeight; }
	bool ShouldWindowClose() const;

	InputSubsystem& GetInputSubsystem() { return WindowInputSubsystem; }

	DWindowCloseEventHandle OnWindowClosed;
	DWindowResizeEventHandle OnWindowResized;

private:
	void WindowCloseEvent();
	void WindowResizeEvent(int32 width, int32 height);
	void WindowInputEvent(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent);
	void WindowCharEvent(char c);
	void WindowCursorEvent(float xpos, float ypos);
	void WindowScrollEvent(float value);

	// GLFW window context
	GLFWwindow* WindowHandle;
	InputSubsystem WindowInputSubsystem;

	int32 WindowWidth;
	int32 WindowHeight;
	std::string WindowTitle;
};