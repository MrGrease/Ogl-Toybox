#pragma once
#include <cstddef>
class linearAllocator
{
public:
	linearAllocator(std::size_t size);
	~linearAllocator();

	void* allocate(std::size_t size, std::size_t alignment);

private:
	unsigned char* m_pBuffer;
	std::size_t m_bufferSize;
	std::size_t m_currentOffset;
};
