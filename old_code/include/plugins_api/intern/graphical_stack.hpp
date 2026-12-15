#pragma once
//
// Created by workstation on 21.10.2026.
//
#include <rdn/fundamentals.hpp>
#include <optional>
#include <string_view>
#include <flat_map>
#include <any>
#include <flat_set>

namespace rdn::plugins_api::graphical_stack
{
	using AnyData = std::any;

	enum class E_FrameBufferFormat : uint8
	{
		RGBA8_UNORM,
		RGBA16_UNORM,
		RGBA8_FLOAT,
		RGBA16_FLOAT,
		RGBA8_UINT,
		RGBA16_UINT
	};

	enum class E_Access : uint8
	{
		SHADER,
		RENDER_TARGET,
		TRANSFER
	};

	struct IF_FrameBuffer_Color final
	{
		E_FrameBufferFormat					format = E_FrameBufferFormat::RGBA8_UNORM;
		std::inplace_vector<E_Access, 3>	access = {  E_Access::RENDER_TARGET, E_Access::TRANSFER, E_Access::SHADER };
		std::optional<f16vec2>				window_surface_size_multiplier = f16vec2(1.0f16, 1.0f16);
		std::string_view					name;
	};

	using IF_FrameResource = std::variant
	<
		IF_FrameBuffer_Color
	>;

	enum class E_ShaderMountPoint : uint8
	{
		VERTEX,
		GEOMETRY,
		TESSELLATION_CTRL,
		TESSELLATION_EVAL,
		PIXEL
	};
	enum class E_ShaderMountPoint2 : uint8
	{
		TASK,
		MESH,
		PIXEL
	};

	struct IF_Shader final
	{
		std::string_view		name;
		E_ShaderMountPoint		mount_point;
	};
	struct IF_Shader2 final
	{
		std::string_view		name;
	};
	struct IF_Shader3 final
	{
		std::string_view		name;
		E_ShaderMountPoint2		mount_point;
	};

	enum class E_ResourceLayout : uint8
	{
		UNDEFINED,
		GENERAL,
		SHADER_WRITE_ONLY,
		SHADER_READ_ONLY,
		TRANSFER_SRC,
		TRANSFER_DST
	};

	struct IF_ProgramDependency final
	{
		std::string_view	resource_name;
		uint8				resource_slot;
		E_ResourceLayout	resource_layout;
	};

	enum class E_ProgramOption : uint8
	{
		ENABLE_BLENDING,
		ENABLE_DEPTH_TEST,
		ENABLE_DEPTH_TEST_WRITE,
		ENABLE_BACKFACE_CULLING
	};
	enum class E_GraphicsPrimitiveTopology : uint8
	{
		POINT,
		LINE_STRIP,
		TRIANGLE,
		TRIANGLE_STRIP
	};
	enum class E_DrawMode : uint8
	{
		POINT,
		LINE,
		FILL
	};

	struct IF_ProgramGraphicalOptions final
	{
		std::flat_set<E_ProgramOption>		options;
		E_GraphicsPrimitiveTopology			topology = E_GraphicsPrimitiveTopology::TRIANGLE;
		E_DrawMode							draw_mode = E_DrawMode::FILL;
	};

	struct IF_ProgramGPU final
	{
		std::string_view								name;
		std::variant
		<
			std::inplace_vector<IF_Shader, 5>
			//std::inplace_vector<IF_Shader2, 1>,		// Currently not available.
			//std::inplace_vector<IF_Shader3, 3>		// Currently not available.
		>												shaders;
		std::inplace_vector<IF_ProgramDependency, 16>	dependencies;
		std::variant
		<
			IF_ProgramGraphicalOptions
			//std::monostate								// Currently not available.
		>												options;
	};
}

namespace rdn::plugins_api::graphical_stack::intern
{
	struct IF_Processor final
	{
		std::optional<IF_ProgramGPU>	program;
		std::vector<IF_FrameResource>	frame_resources;
	};
	class ProcessorPrototype
	{
	public:
		ProcessorPrototype() = delete;
		ProcessorPrototype(std::string_view name, IF_Processor processor_info);
		virtual ~ProcessorPrototype() = default;
	};
	/*
	template<typename FRAME_RESOURCE_T>
	class FramePrototype final
	{
	private:
		using Storage = std::flat_map<std::string_view, FRAME_RESOURCE_T>;
		Storage resources;
	public:
		FramePrototype() = default;
		~FramePrototype() = default;

		[[nodiscard]] FRAME_RESOURCE_T operator[](std::string_view name) const
		{
			assert(this->resources.contains(name));
			return this->resources.at(name);
		}
		[[nodiscard]] Storage& storage()
		{
			return this->resources;
		}
	};*/
}