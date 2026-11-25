#include "pch.h"
#include "BufferLayout.h"

#include "glad/glad.h"


uint32 Utils::GetShaderDataTypeSize(EShaderDataType type)
{
	switch (type)
	{
	case EShaderDataType::None:		return 0;
	case EShaderDataType::Float:		return 4;
	case EShaderDataType::Float2:	return 8;
	case EShaderDataType::Float3:	return 12;
	case EShaderDataType::Float4:	return 16;
	case EShaderDataType::Mat3:		return 36;
	case EShaderDataType::Mat4:		return 64;
	case EShaderDataType::int32:		return 4;
	case EShaderDataType::Int2:		return 8;
	case EShaderDataType::Int3:		return 12;
	case EShaderDataType::Int4:		return 16;
	case EShaderDataType::Bool:		return 1;
	}

	ASSERT(false, "Unknown EShaderDataType");
	return 0;
}

uint32 Utils::GetShaderDataTypeComponentCount(EShaderDataType type)
{
	switch (type)
	{
	case EShaderDataType::None:		return 0;
	case EShaderDataType::Float:		return 1;
	case EShaderDataType::Float2:	return 2;
	case EShaderDataType::Float3:	return 3;
	case EShaderDataType::Float4:	return 4;
	case EShaderDataType::Mat3:		return 9;
	case EShaderDataType::Mat4:		return 16;
	case EShaderDataType::int32:		return 1;
	case EShaderDataType::Int2:		return 2;
	case EShaderDataType::Int3:		return 3;
	case EShaderDataType::Int4:		return 4;
	case EShaderDataType::Bool:		return 1;
	}

	ASSERT(false, "Unknown EShaderDataType");
	return 0;
}

GLenum Utils::GetShaderDataTypeToOpenGLBaseType(EShaderDataType type)
{
	switch (type)
	{
	case EShaderDataType::None:		return GL_FALSE;

	case EShaderDataType::Float:
	case EShaderDataType::Float2:
	case EShaderDataType::Float3:
	case EShaderDataType::Float4:
	case EShaderDataType::Mat3:
	case EShaderDataType::Mat4:		return GL_FLOAT;

	case EShaderDataType::int32:
	case EShaderDataType::Int2:
	case EShaderDataType::Int3:
	case EShaderDataType::Int4:      return GL_INT;

	case EShaderDataType::Bool:		return GL_INT;
	}

	ASSERT(false, "Unknown EShaderDataType");
	return 0;
}

void FBufferLayout::CalculateOffsetAndStride()
{
	uint32 offset = 0;
	for (auto& element : Elements)
	{
		element.Offset = offset;
		offset += element.Size;
		Stride += element.Size;

		Size += Utils::GetShaderDataTypeComponentCount(element.Type);
	}
}