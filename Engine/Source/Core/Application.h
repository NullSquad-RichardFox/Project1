#pragma once


class Window;

class Application
{
public:
	Application();

	void Initialize();
	void Run();
	void Shutdown();

	inline static const std::shared_ptr<Window>& GetWindow() { return sAppInstance->MainWindow; }

private:
	inline static Application* sAppInstance = nullptr;

	std::shared_ptr<Window> MainWindow;
};