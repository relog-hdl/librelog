#pragma once

#include "ast.hpp"

#include "temp_ptr.h"

#include <cassert>

namespace librelog::ast
{

template<typename NodeType, typename... Args>
std::shared_ptr<IRelogNode>
make_node(Args&&... args)
{
	NodeType* node_ptr = new NodeType(std::forward<Args>(args)...);
	std::shared_ptr<IRelogNode> node = std::shared_ptr<IRelogNode>(reinterpret_cast<IRelogNode*>(node_ptr));
	return node;
}

template<typename NodeType>
librelogstd::temp_ptr<NodeType>
as_node(std::shared_ptr<IRelogNode> node)
{
	assert(CompileTypeToRelogNodeType<NodeType> == node->getType());
	IRelogNode* node_ptr_int = node.get();
	NodeType* node_ptr_cast = reinterpret_cast<NodeType*>(node_ptr_int);
	librelogstd::temp_ptr<NodeType> node_ptr = librelogstd::temp_ptr<NodeType>{node_ptr_cast};
	return node_ptr;
}

inline void
RelogPrintNodeVisitor::pushTab()
{
	m_tabs.push_back('\t');
}

inline void
RelogPrintNodeVisitor::popTab()
{
	m_tabs.pop_back();
}

inline void
RelogPrintNodeVisitor::printTabs()
{
	m_o << m_tabs;
}

inline void
RelogLinkNodeVisitor::popStack()
{
	m_link_stack.pop_front();
}

} // namespace librelog::ast
