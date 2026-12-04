#include "pch.h"
#include "Camera.h"
#include "Utility/Time.h"
#include "Core/Application.h"
#include "Core/Window.h"

#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/quaternion.hpp"


Camera::Camera(float aspectRatio, float zoomLevel, ECameraMode cameraMode, bool bStatic, float fov)
	:AspectRatio(aspectRatio), ZoomLevel(zoomLevel), FieldOfVision(fov), Rotation(0.0f), Position(0.0f), ProjectionMat(1.0f), ViewMat(1.0f), ViewProjectionMat(1.0f), CameraMode(cameraMode)
{
	MovementSpeed = 10.f;
	RotationSpeed = 5.f;

	RecalculateMatrices();
	WindowResizeEventHandle = Application::GetWindow()->OnWindowResized.BindEvent(this, BIND_FUNCTION(Camera::OnWindowResize));

	auto& input = Application::GetWindow()->GetInputSubsystem();
	
	FInputMapping mapping;
	mapping.BindAction(BIND_FUNCTION(Camera::MoveForward),	Keys::W,		 ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindAction(BIND_FUNCTION(Camera::MoveBackward), Keys::S,		 ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindAction(BIND_FUNCTION(Camera::MoveLeft),		Keys::A,		 ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindAction(BIND_FUNCTION(Camera::MoveRight),	Keys::D,		 ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindAction(BIND_FUNCTION(Camera::MoveUp),		Keys::Space,	 ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindAction(BIND_FUNCTION(Camera::MoveDown),		Keys::LeftShift, ETriggerEvent::Pressed | ETriggerEvent::Repeated);
	mapping.BindMousePosition(BIND_FUNCTION(Camera::OnMouseMovement));

	InputMappingHandle = Application::GetWindow()->GetInputSubsystem().AddInputMapping(mapping);
}

Camera::~Camera()
{
	Application::GetWindow()->OnWindowResized.CancelEvent(WindowResizeEventHandle);
	Application::GetWindow()->GetInputSubsystem().RemoveInputMapping(InputMappingHandle);
}

void Camera::OnUpdate(float deltaTime)
{
	if (bUpdateMatrices) RecalculateMatrices();
}

void Camera::SetZoomLevel(float zoomLevel)
{
	ZoomLevel = zoomLevel;
	bUpdateMatrices = true;
}

void Camera::SetRotation(glm::vec3 rotation)
{
	Rotation = rotation;
	bUpdateMatrices = true;
}

void Camera::SetPosition(glm::vec3 position)
{
	Position = position;
	bUpdateMatrices = true;
}

void Camera::RecalculateMatrices()
{
	switch (CameraMode)
	{
	case ECameraMode::Orthographic:
		ProjectionMat = glm::ortho<float>(-AspectRatio * ZoomLevel, AspectRatio * ZoomLevel, -ZoomLevel, ZoomLevel, -1, 1);
		break;
	
	case ECameraMode::Perspective:
		ProjectionMat = glm::perspective(FieldOfVision, AspectRatio, 0.1f, 1000.f);
		break;
	}
	
	glm::quat q(Rotation);
	ViewMat = glm::inverse(glm::translate(glm::mat4(1.0f), Position) * glm::toMat4(q));
	ViewProjectionMat = ProjectionMat * ViewMat;

	bUpdateMatrices = false;
}

void Camera::OnWindowResize(int32 width, int32 height)
{
	AspectRatio = (float)width / (float)height;
	bUpdateMatrices = true;
}

void Camera::OnMouseMovement(float xoffset, float yoffset)
{
	Rotation.x += xoffset * RotationSpeed * Time::GetDelatTime();
	Rotation.y += yoffset * RotationSpeed * Time::GetDelatTime();
	bUpdateMatrices = true;
}

void Camera::MoveForward()
{
	Position += glm::vec3(MovementSpeed * Time::GetDelatTime(), 0, 0);
	bUpdateMatrices = true;
}

void Camera::MoveBackward()
{
	Position += glm::vec3(-MovementSpeed * Time::GetDelatTime(), 0, 0);
	bUpdateMatrices = true;
}

void Camera::MoveLeft()
{
	Position += glm::vec3(0, MovementSpeed * Time::GetDelatTime(), 0);
	bUpdateMatrices = true;
}

void Camera::MoveRight()
{
	Position += glm::vec3(0, -MovementSpeed * Time::GetDelatTime(), 0);
	bUpdateMatrices = true;
}

void Camera::MoveUp()
{
	Position += glm::vec3(0, 0, MovementSpeed * Time::GetDelatTime());
	bUpdateMatrices = true;
}

void Camera::MoveDown()
{
	Position += glm::vec3(0, 0, -MovementSpeed * Time::GetDelatTime());
	bUpdateMatrices = true;
}

