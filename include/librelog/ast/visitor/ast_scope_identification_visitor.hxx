#pragma once

#include "ast_scope_identification_visitor.hpp"

namespace librelog::ast
{

inline void
RelogScopeIdentificationNodeVisitor::descope()
{
	m_scope_stack.pop();
}

} // namespace librelog::ast
