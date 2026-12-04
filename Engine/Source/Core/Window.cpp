#include "pch.h"
#include "Window.h"
#include "Render/RenderCommand.h"

#include "glad/glad.h"
#include "GLFW/glfw3.h"


Window::Window()
{
	WindowTitle = "Project 1";
	WindowWidth = 1920;
	WindowHeight = 1080;
	
	//GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	WindowHandle = glfwCreateWindow(WindowWidth, WindowHeight, WindowTitle.c_str(), nullptr, nullptr);
	glfwMakeContextCurrent(WindowHandle);

	int32 status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	ASSERT(status, "Glad failed to load!");

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glDepthFunc(GL_LESS);

	glfwSetWindowUserPointer(WindowHandle, this);
	glfwSetWindowCloseCallback(WindowHandle, [](GLFWwindow* window)
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowCloseEvent();
		});

	glfwSetWindowSizeCallback(WindowHandle, [](GLFWwindow* window, int32 width, int32 height) 
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowResizeEvent(width, height);
		});

	glfwSetKeyCallback(WindowHandle, [](GLFWwindow* window, int32 key, int32 scancode, int32 action, int32 mods) 
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowInputEvent((Keys::EKeyType)key, FModifierKeys(mods), (ETriggerEvent)action);
		});

	glfwSetMouseButtonCallback(WindowHandle, [](GLFWwindow* window, int32 button, int32 action, int32 mods)
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowInputEvent((Keys::EKeyType)(button + 400), FModifierKeys(mods), (ETriggerEvent)action);
		});

	glfwSetCharCallback(WindowHandle, [](GLFWwindow* window, uint32 codepoint) 
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowCharEvent((char)codepoint);
		});

	glfwSetCursorPosCallback(WindowHandle, [](GLFWwindow* window, double xpos, double ypos) 
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowCursorEvent((float)xpos, (float)ypos);
		});

	glfwSetScrollCallback(WindowHandle, [](GLFWwindow* window, double xoffset, double yoffset) 
		{
			Window* win = (Window*)glfwGetWindowUserPointer(window);
			win->WindowScrollEvent((float)yoffset);
		});
}

Window::~Window()
{
	glfwDestroyWindow(WindowHandle);
	WindowHandle = nullptr;
}

void Window::OnUpdate(float deltaTime)
{	
	glfwPollEvents();
	glfwSwapBuffers(WindowHandle);

	WindowInputSubsystem.OnUpdate(deltaTime);
}

bool Window::ShouldWindowClose() const
{
	return glfwWindowShouldClose(WindowHandle);
}

void Window::WindowCloseEvent()
{
	OnWindowClosed.Broadcast();

	glfwSetWindowShouldClose(WindowHandle, GLFW_TRUE);
}

void Window::WindowResizeEvent(int32 width, int32 height)
{
	WindowWidth = width;
	WindowHeight = height;
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);

	OnWindowResized.Broadcast(width, height);
}

void Window::WindowInputEvent(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent)
{
	WindowInputSubsystem.KeyTriggered(key, modKeys, triggerEvent);
}

void Window::WindowCharEvent(char c)
{
	// to do 
}

void Window::WindowCursorEvent(float xpos, float ypos)
{
	// to do
}

void Window::WindowScrollEvent(float value)
{
	// to do
}