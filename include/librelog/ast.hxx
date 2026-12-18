#pragma once

#include "ast.hpp"

#include "location_reference.h"

#include <cassert>

namespace librelog::ast
{

template<typename NodeType, typename PtrNodeType, typename... Args>
std::shared_ptr<PtrNodeType>
make_node(LocationReference loc, Args&&... args)
{
	static_assert(std::derived_from<PtrNodeType, IRelogNode>, "PtrNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, PtrNodeType>, "NodeType must be a PtrNodeType");

	// node is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	NodeType* node_ptr = new NodeType(std::forward<Args>(args)...);

	std::shared_ptr<NodeType> node = std::shared_ptr<NodeType>(node_ptr);
	node->m_self_ptr = std::static_pointer_cast<IRelogNode>(node);
	node->m_loc = std::move(loc);

	return node;
}

template<typename NodeType, typename FromNodeType>
std::shared_ptr<NodeType>
as_node(std::shared_ptr<FromNodeType> node)
{
	static_assert(!std::is_same_v<NodeType, FromNodeType>, "Converting to the same type is not allowed (call to as_node for no reason)");

	static_assert(std::derived_from<FromNodeType, IRelogNode>, "FromNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, FromNodeType>, "NodeType must be a FromNodeType");

	assert(CompileTypeToRelogNodeType<NodeType> == node->getType());

	return std::static_pointer_cast<NodeType>(node);
}

template<typename NodeType, typename FromNodeType>
std::shared_ptr<NodeType>
to_node(std::shared_ptr<FromNodeType> node)
{
	static_assert(!std::is_same_v<NodeType, FromNodeType>, "Converting to the same type is not allowed (call to to_node for no reason)");

	static_assert(std::derived_from<FromNodeType, IRelogNode>, "FromNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, IRelogNode>, "NodeType must be an IRelogNode");

	return std::dynamic_pointer_cast<NodeType>(node);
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
