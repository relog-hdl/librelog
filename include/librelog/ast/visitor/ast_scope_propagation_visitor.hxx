#pragma once

#include "ast_scope_propagation_visitor.hpp"

namespace librelog::ast
{

inline void
RelogScopePropagationNodeVisitor::descope()
{
	m_scope_stack.pop();
}

} // namespace librelog::ast
