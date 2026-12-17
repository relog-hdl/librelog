#pragma once

#include "ast.hpp"

#include "location_reference.h"
#include "temp_ptr.h"

#include <cassert>

namespace librelog::ast
{

template<typename NodeType, typename... Args>
std::shared_ptr<IRelogNode>
make_node(LocationReference loc, Args&&... args)
{
	NodeType* node_ptr = new NodeType(std::forward<Args>(args)...);
	std::shared_ptr<IRelogNode> node = std::shared_ptr<IRelogNode>(reinterpret_cast<IRelogNode*>(node_ptr));
	node->m_self_ptr = node;
	node->m_loc = std::move(loc);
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

inline std::shared_ptr<librelog::scope::RelogScope>
IRelogNode::getScope()
{
	return std::shared_ptr{m_scope};
}

inline std::shared_ptr<librelog::symbol::RelogSymbolTable>
IRelogNode::getSymbolTable()
{
	return std::shared_ptr{m_symbol_table};
}

} // namespace librelog::ast
