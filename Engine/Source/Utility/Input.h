#pragma once


namespace Keys
{
	enum EKeyType : uint16_t
	{
		// From glfw3.h
		Space = 32,
		Apostrophe = 39, /* ' */
		Comma = 44, /* , */
		Minus = 45, /* - */
		Period = 46, /* . */
		Slash = 47, /* / */

		D0 = 48, /* 0 */
		D1 = 49, /* 1 */
		D2 = 50, /* 2 */
		D3 = 51, /* 3 */
		D4 = 52, /* 4 */
		D5 = 53, /* 5 */
		D6 = 54, /* 6 */
		D7 = 55, /* 7 */
		D8 = 56, /* 8 */
		D9 = 57, /* 9 */

		Semicolon = 59, /* ; */
		Equal = 61, /* = */

		A = 65,
		B = 66,
		C = 67,
		D = 68,
		E = 69,
		F = 70,
		G = 71,
		H = 72,
		I = 73,
		J = 74,
		K = 75,
		L = 76,
		M = 77,
		N = 78,
		O = 79,
		P = 80,
		Q = 81,
		R = 82,
		S = 83,
		T = 84,
		U = 85,
		V = 86,
		W = 87,
		X = 88,
		Y = 89,
		Z = 90,

		LeftBracket = 91,  /* [ */
		Backslash = 92,  /* \ */
		RightBracket = 93,  /* ] */
		GraveAccent = 96,  /* ` */

		World1 = 161, /* non-US #1 */
		World2 = 162, /* non-US #2 */

		/* Function keys */
		Escape = 256,
		Enter = 257,
		Tab = 258,
		Backspace = 259,
		Insert = 260,
		Delete = 261,
		Right = 262,
		Left = 263,
		Down = 264,
		Up = 265,
		PageUp = 266,
		PageDown = 267,
		Home = 268,
		End = 269,
		CapsLock = 280,
		ScrollLock = 281,
		NumLock = 282,
		PrintScreen = 283,
		Pause = 284,
		F1 = 290,
		F2 = 291,
		F3 = 292,
		F4 = 293,
		F5 = 294,
		F6 = 295,
		F7 = 296,
		F8 = 297,
		F9 = 298,
		F10 = 299,
		F11 = 300,
		F12 = 301,
		F13 = 302,
		F14 = 303,
		F15 = 304,
		F16 = 305,
		F17 = 306,
		F18 = 307,
		F19 = 308,
		F20 = 309,
		F21 = 310,
		F22 = 311,
		F23 = 312,
		F24 = 313,
		F25 = 314,

		/* Keypad */
		KP0 = 320,
		KP1 = 321,
		KP2 = 322,
		KP3 = 323,
		KP4 = 324,
		KP5 = 325,
		KP6 = 326,
		KP7 = 327,
		KP8 = 328,
		KP9 = 329,
		KPDecimal = 330,
		KPDivide = 331,
		KPMultiply = 332,
		KPSubtract = 333,
		KPAdd = 334,
		KPEnter = 335,
		KPEqual = 336,

		LeftShift = 340,
		LeftControl = 341,
		LeftAlt = 342,
		LeftSuper = 343,
		RightShift = 344,
		RightControl = 345,
		RightAlt = 346,
		RightSuper = 347,
		Menu = 348,

		LeftMouseButton = 400,
		RightMouseButton = 401,
		MiddleMoseButton = 402,
		MouseButton4 = 403,
		MouseButton5 = 404
	};
}

enum class ETriggerEvent : uint8
{
	Released = 0,
	Pressed = 1 << 0,
	Repeated = 1 << 1
};

constexpr uint8 operator| (const ETriggerEvent& a, const ETriggerEvent& b)
{
	return (uint8)a | (uint8)b;
}

constexpr uint8 operator| (const uint8& a, const ETriggerEvent& b)
{
	return a | (uint8)b;
}

constexpr uint8 operator| (const ETriggerEvent& a, const uint8& b)
{
	return (uint8)a | b;
}

struct FModifierKeys
{
	bool bShift;
	bool bControl;
	bool bAlt;
	bool bSuper;

public:
	FModifierKeys(int32 modKeys)
	{
		bShift = (bool)(modKeys % 2);
		bControl = (bool)((modKeys >> 1) % 2);
		bAlt = (bool)((modKeys >> 2) % 2);
		bSuper = (bool)((modKeys >> 3) % 2);
	}

	FModifierKeys()
		:bShift(false), bControl(false), bAlt(false), bSuper(false) {
	}

	FModifierKeys(bool bShift, bool bControl, bool bAlt, bool bSuper)
		:bShift(bShift), bControl(bControl), bAlt(bAlt), bSuper(bSuper) {
	}

	bool operator==(int32 modKeys) const
	{
		int32 thisModKeys = (int32)bShift + 2 * (int32)bControl + 4 * (int32)bAlt + 8 * (int32)bSuper;
		return thisModKeys == modKeys;
	}

	bool operator==(FModifierKeys modKeys) const
	{
		return bShift == modKeys.bShift && bControl == modKeys.bControl && bAlt == modKeys.bAlt && bSuper == modKeys.bSuper;
	}

	FModifierKeys operator&(FModifierKeys modKeys) const
	{
		FModifierKeys out;
		out.bShift = bShift && modKeys.bShift;
		out.bControl = bControl && modKeys.bControl;
		out.bAlt = bAlt && modKeys.bAlt;
		out.bSuper = bSuper && modKeys.bSuper;
		return out;
	}
};

struct FInputMapping
{
	typedef std::function<void()> ActionCallback;
	typedef std::function<void(float, float)> AxisCallback;

	struct FBindingData
	{
		Keys::EKeyType KeyType;
		FModifierKeys ModKeys;
		uint8 TriggerEvent;
		bool bConsumeInput;
		ActionCallback FunctionCallback;
	};

	struct FAxisData
	{
		bool bConsumeInput;
		AxisCallback FunctionCallback;
	};


public:
	void ProcessInputEvent(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent, bool& outConsumeInput) const;
	void ProcessMouseMovement(float xoffset, float yoffset, bool& outConsumeInput) const;
	void BindAction(ActionCallback callback, Keys::EKeyType key, uint8 triggerEvent, FModifierKeys modKeys = FModifierKeys(), bool bConsumeInput = false);
	void BindMousePosition(AxisCallback callback, bool bConsumeInput = false);

private:
	std::unordered_map<Keys::EKeyType, std::vector<FBindingData>> BoundActions;
	std::vector<FAxisData> BoundAxes;
};

class InputSubsystem
{
public:
	void OnUpdate(float deltaTime);

	void KeyTriggered(Keys::EKeyType key, FModifierKeys modKeys, ETriggerEvent triggerEvent);
	void MouseMoved(float xpos, float ypos);

	FUUID AddInputMapping(const FInputMapping& mapping, uint32 priority = 0);
	void RemoveInputMapping(FUUID mappingID);

	static glm::vec2 GetMousePosition();
	static float GetMousePositionX();
	static float GetMousePositionY();

private:
	std::unordered_map<Keys::EKeyType, FUUID> PressedKeys;
	std::map<uint32, std::unordered_map<FUUID, FInputMapping>, std::greater<uint32>> BoundMappings;

	float MousePosX, MousePosY;
	float MouseOffsetX, MouseOffsetY;
};