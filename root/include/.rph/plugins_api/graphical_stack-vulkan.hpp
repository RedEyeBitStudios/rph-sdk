#pragma once
//
// Created by workstation on 25.10.2026.
//
#include "intern/graphical_stack.hpp"
#include <flat_map>

#include <vulkan/vulkan.h>

namespace rdn::plugins_api::graphical_stack
{
	struct Frame_Vulkan_PixelBuffer final
	{
		VkImage			image;
		VkImageView		image_view;
	};
	struct Frame_Vulkan_ConstantBuffer final
	{
		VkBuffer buffer;
	};
	struct Frame_Vulkan_Pipeline final
	{
		VkPipeline			pipeline;
		VkPipelineLayout	layout;
	};
	union Frame_Vulkan_SyncPrimitive final
	{
		VkFence			fence;
		VkSemaphore		semaphore;
	};

	using Frame_Vulkan_Resource = std::variant
	<
		Frame_Vulkan_PixelBuffer,
		Frame_Vulkan_ConstantBuffer,
		Frame_Vulkan_Pipeline,
		Frame_Vulkan_SyncPrimitive
	>;

	//using Frame_Vulkan = intern::FramePrototype<Frame_Vulkan_Resource>;

	//using Processor_Vulkan = ;

	/*
	class Processor_Vulkan : public intern::ProcessorPrototype
	{
	public:
		Processor_Vulkan(std::string_view name, std::optional<std::string_view> gpu_program);
		~Processor_Vulkan() override = default;
		virtual void process(VkCommandBuffer cmd, const Frame_Vulkan& frame, AnyData) const;
	};
	*/
}