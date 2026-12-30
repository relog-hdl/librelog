#pragma once

#include "scope_table_link_visitor.h"

#include <librelog/scope/scope.hpp>
#include <librelog/symbol/symbol.hpp>

#include <stack>

namespace librelog::scope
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

} // namespace librelog::scope

#include "scope_table_link_visitor.hxx"
