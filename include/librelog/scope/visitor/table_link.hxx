#pragma once

#include "table_link.hpp"

namespace librelog::scope::visitor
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

} // namespace librelog::scope::visitor
