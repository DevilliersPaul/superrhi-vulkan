#pragma once
#include "IBuffer.h"
#include <volk.h>


class VulkanDevice;
class VulkanBuffer final : public IBuffer {
public:
	VulkanBuffer() = default;
	~VulkanBuffer() override = default;

	void CreateVertexBuffer(IDevice* device, const void* vertexData, uint32_t dataSize)override;
	void Cleanup()override;

	VkBuffer GetBuffer() const { return buffer_; }

private:
	VulkanDevice* device_ = nullptr;
	VkBuffer buffer_ = VK_NULL_HANDLE;
	VkDeviceMemory memory_ = VK_NULL_HANDLE;

	uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

};