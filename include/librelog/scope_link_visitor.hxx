#pragma once

#include "scope_link_visitor.hpp"

namespace librelog::scope
{

inline void
RelogLinkScopeVisitor::pushStack(RelogScope& scope)
{
	m_link_stack.push(scope.m_self_ptr.lock());
}

inline void
RelogLinkScopeVisitor::popStack()
{
	m_link_stack.pop();
}

} // namespace librelog::scope
