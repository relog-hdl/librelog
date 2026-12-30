#pragma once

#include "link.hpp"

#include <cassert>

namespace librelog::ast::visitor
{

inline void
RelogLinkNodeVisitor::pushStack(IRelogNode& node)
{
	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	m_link_stack.push(node_ptr);
}

inline void
RelogLinkNodeVisitor::popStack()
{
	m_link_stack.pop();
}

} // namespace librelog::ast::visitor
