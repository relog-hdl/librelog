#pragma once

#include "scope_table_link_visitor.hpp"

namespace librelog::scope
{

inline void
RelogTableLinkScopeVisitor::pushStack(RelogScope& scope)
{
	m_symbol_table_stack.push(scope.m_symbol_table);
}

inline void
RelogTableLinkScopeVisitor::popStack()
{
	m_symbol_table_stack.pop();
}

} // namespace librelog::scope
