#pragma once

#include "scope_identification.hpp"

namespace librelog::ast::visitor
{

inline void
RelogScopeIdentificationNodeVisitor::descope()
{
	m_scope_stack.pop();
}

} // namespace librelog::ast::visitor
