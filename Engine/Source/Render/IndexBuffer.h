#pragma once


class IndexBuffer
{
public:
	IndexBuffer(uint32* indices, uint32 count);
	IndexBuffer(const uint32* indices, uint32 count);
	~IndexBuffer();

	void Bind();
	void Unbind();

	uint32 GetCount() const { return Count; };
private:
	uint32 BufferID;
	uint32 Count;
};