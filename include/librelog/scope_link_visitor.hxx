#pragma once

#include "scope_link_visitor.hpp"

#include <cassert>

namespace librelog::scope
{

inline void
RelogLinkScopeVisitor::pushStack(RelogScope& scope)
{
	librelogstd::synced_ptr<RelogScope> scope_ptr = scope.m_self_ptr.lock();

	// a valid scope will always have a valid self_ptr
	assert(scope_ptr);

	m_link_stack.push(scope_ptr);
}

inline void
RelogLinkScopeVisitor::popStack()
{
	m_link_stack.pop();
}

} // namespace librelog::scope
