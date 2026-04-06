#include "MemoryManagers/linearAllocator.h"

linearAllocator::linearAllocator(std::size_t size)
    : m_bufferSize(size)
    , m_currentOffset(0)
    , m_pBuffer(new unsigned char[size])
{
}

linearAllocator::~linearAllocator()
{
	delete[] m_pBuffer;
}

uintptr_t alignForward(uintptr_t p, size_t alignment) {
	size_t mod = p % alignment;
	if (mod == 0) return p;
	return p + (alignment - mod);
}

void* linearAllocator::allocate(std::size_t size, std::size_t alignment)
{
    // Current pointer inside the buffer
    std::size_t currentAddress = (std::size_t)(m_pBuffer + m_currentOffset);

    // Align it upward
    std::size_t alignedAddress = alignForward(currentAddress, alignment);

    // How many bytes we skipped to reach that alignment?
    std::size_t adjustment = alignedAddress - currentAddress;

    // Check overflow
    if (m_currentOffset + adjustment + size > m_bufferSize)
        return nullptr;

    // Apply the alignment adjustment
    m_currentOffset += adjustment;

    // Now alignedAddress is the true start of user memory
    void* userPtr = (void*)(m_pBuffer + m_currentOffset);

    // Mark used bytes
    m_currentOffset += size;

    return userPtr;
}
