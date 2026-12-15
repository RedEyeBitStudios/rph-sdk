#pragma once
//
// Created by workstation on 7.09.2026.
//
#include "fundamentals.hpp"
#include <flat_set>
#include <initializer_list>

namespace rdn
{
	using CommandCPU = uint64;

	enum class E_CommandTargetCPU : uint16
	{
		EXECUTE,
		EXECUTE_ASYNC,
		WAIT
	};

	using F_CommandCPU = void(*)();

	struct IF_CommandCPU
	{
		E_CommandTargetCPU command_target;
		F_CommandCPU command;
	};

	class CommandGraphCPU final
	{
	private:
		std::vector<IF_CommandCPU> commands;
		std::flat_set<F_CommandCPU> commands_list;
	public:
		explicit CommandGraphCPU(std::initializer_list<IF_CommandCPU> list);
		~CommandGraphCPU() = default;
	};
}

namespace rdn$
{
	extern const rdn::CommandGraphCPU app_startup_command_graph;
}