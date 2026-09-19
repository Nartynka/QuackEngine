#include "IndexBuffer.h"

#include <GL\glew.h>

#include "Assert.h"

namespace Quack
{
	IndexBuffer::IndexBuffer(const int* data, unsigned int count) 
		: count(count)
	{
		QUACK_ASSERT(data != nullptr && /**data==0 && */count!=0, "Data for index buffer is nullptr or doesn't start with 0!!");

		glGenBuffers(1, &bufferId);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferId);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, GL_STATIC_DRAW);
	}

	IndexBuffer::~IndexBuffer()
	{
		glDeleteBuffers(1, &bufferId);
	}

	void IndexBuffer::Bind() const
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferId);
	}

	void IndexBuffer::Unbind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

}
