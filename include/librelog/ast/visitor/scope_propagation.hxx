#pragma once

#include "scope_propagation.hpp"

namespace librelog::ast::visitor
{

inline void
RelogScopePropagationNodeVisitor::descope()
{
	m_scope_stack.pop();
}

} // namespace librelog::ast::visitor
