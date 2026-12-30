#pragma once

#include "table_link.h"

#include <librelog/scope/scope.hpp>
#include <librelog/symbol/symbol.hpp>

#include <stack>

namespace librelog::scope::visitor
{

class RelogTableLinkScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::stack<librelogstd::synced_ptr<librelog::symbol::RelogSymbolTable>> m_symbol_table_stack;

	protected:
		void link(RelogScope& scope);

		inline void pushStack(RelogScope& scope);

		inline void popStack();
};

} // namespace librelog::scope::visitor

#include "table_link.hxx"
