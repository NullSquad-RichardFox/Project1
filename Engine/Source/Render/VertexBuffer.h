#pragma once

#include "BufferLayout.h"


class VertexBuffer
{
public:
	VertexBuffer(uint32 size);
	VertexBuffer(float* vertices, uint32 size);
	VertexBuffer(const float* vertices, uint32 size);
	~VertexBuffer();

	void Bind();
	void Unbind();

	void SetLayout(const FBufferLayout& layout) { Layout = layout; };
	const FBufferLayout& GetLayout() const { return Layout; };
private:
	FBufferLayout Layout;
	uint32 BufferID;
};