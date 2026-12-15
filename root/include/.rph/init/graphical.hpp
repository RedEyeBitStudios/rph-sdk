#pragma once
//
// Created by workstation on 5.09.2026.
//
#include "../fundamentals.hpp"
#include <flat_set>

namespace rdn
{


	/*
	class I_GraphicalCore final
	{
	public:
		static void appendFrameStack(std::string_view name, IF_GraphicalFrameResource info);
	};
	*/

	/*
	RDN_SDK_MAKE_HANDLE(GraphicalPass)
	RDN_SDK_MAKE_HANDLE(GraphicalPipeline)
	RDN_SDK_MAKE_HANDLE(GraphicalProcessor);
	RDN_SDK_MAKE_HANDLE(GraphicalGraph);

	using Target = std::inplace_vector<char, 32>;

	enum class E_GraphicsPipelineSetting : uint8
	{
		BLENDING,
		DEPTH_TEST,
		DEPTH_TEST_WRITE,
		BACKFACE_CULLING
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

	struct IF_ShaderSetGraphical final
	{
		std::string_view vertex;
		std::string_view geometry;
		std::string_view tessellation_ctrl;
		std::string_view tessellation_eval;
		std::string_view pixel;
	};
	struct IF_ShaderSetGraphical2 final
	{
		std::string_view task;
		std::string_view mesh;
		std::string_view pixel;
	};
	struct IF_ShaderSetCompute final
	{
		std::string_view compute;
	};
	using IF_ShaderSet = std::variant
	<
		IF_ShaderSetGraphical,
		IF_ShaderSetGraphical2,
		IF_ShaderSetCompute
	>;
	struct IF_Binding final
	{
		Target target;
		uint8 location;
	};
	struct IF_Pipeline final
	{
		Target target;
		IF_ShaderSet shaders;
		uint8 viewports_count = 0;
		std::inplace_vector<E_GraphicsPipelineSetting, 8> features;
		std::inplace_vector<IF_Binding, 32> bindings;
		E_GraphicsPrimitiveTopology topology = E_GraphicsPrimitiveTopology::TRIANGLE;
		E_DrawMode draw_mode = E_DrawMode::FILL;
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
	struct IF_Transition final
	{
		Target target;
		E_ResourceLayout layout;
	};


	struct IF_Pass final
	{
		Target target;
		std::inplace_vector<IF_Transition, 16> transitions;
	};



	class I_GraphicalBuilder final
	{
	public:
		GraphicalPass				addGraphicalPass(std::variant<IF_Pass, GraphicalPass> pass);


	};

	class I_GraphicalCore final
	{
	private:

	public:
	};
	*/

	enum class E_GraphicalStack_PixelBufferUsage : uint8
	{
		SHADER_SAMPLER,
		COMPUTE_STORAGE,
		RENDER_TARGET
	};

	enum class E_GraphicalStack_PixelBufferFormat : uint8
	{
		RGBA8_UNORM,
		R8_UNORM,
		RGBA16_UNORM,
		RGBA16_FLOAT,
		DEPTH16,
		DEPTH24_STENCIL8,
		DEPTH32
	};

	struct IF_GraphicalStack_FrameStack_PixelBuffer final
	{
		std::flat_set<E_GraphicalStack_PixelBufferUsage>	usages;
		E_GraphicalStack_PixelBufferFormat					format;
		std::variant<float16, ui16vec2>						size;
	};
}