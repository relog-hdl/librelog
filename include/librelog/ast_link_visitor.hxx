#pragma once

#include "ast_link_visitor.hpp"

namespace librelog::ast
{

inline void
RelogLinkNodeVisitor::pushStack(IRelogNode& node)
{
	m_link_stack.push(node.m_self_ptr.lock());
}

inline void
RelogLinkNodeVisitor::popStack()
{
	m_link_stack.pop();
}

} // namespace librelog::ast
