#pragma once

#include "ast_link_visitor.hpp"

namespace librelog::ast
{

inline void
RelogLinkNodeVisitor::popStack()
{
	m_link_stack.pop();
}

} // namespace librelog::ast
