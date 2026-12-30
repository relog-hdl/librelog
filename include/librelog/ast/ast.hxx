#pragma once

#include "ast.hpp"

#include <librelog/location_reference.hpp>

#include <cassert>

namespace librelog::ast
{

template<typename NodeType, typename PtrNodeType, typename... Args>
librelogstd::synced_ptr<PtrNodeType>
make_node(LocationReference loc, Args&&... args)
{
	static_assert(std::derived_from<PtrNodeType, IRelogNode>, "PtrNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, PtrNodeType>, "NodeType must be a PtrNodeType");

	// node is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	NodeType* node_ptr = new NodeType(std::forward<Args>(args)...);

	librelogstd::synced_ptr<NodeType> node = librelogstd::synced_ptr<NodeType>(node_ptr);
	node->m_self_ptr = static_pointer_cast<IRelogNode>(node);
	node->m_loc = std::move(loc);

	return node;
}

template<typename NodeType, typename PtrNodeType, typename... Args>
librelogstd::synced_ptr<PtrNodeType>
replace_node(librelogstd::synced_ptr<PtrNodeType> node_ptr, Args&&... args)
{
	static_assert(std::derived_from<PtrNodeType, IRelogNode>, "PtrNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, PtrNodeType>, "NodeType must be a PtrNodeType");

	librelogstd::synced_ptr<PtrNodeType> node_ptr_extracted = node_ptr.extract();

	// node is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	NodeType* node_ptr_new = new NodeType(std::forward<Args>(args)...);
	node_ptr_new->m_loc = node_ptr_extracted->m_loc;

	node_ptr.reset(node_ptr_new);
	node_ptr_new->m_self_ptr = static_pointer_cast<IRelogNode>(node_ptr);

	node_ptr_extracted->m_self_ptr = static_pointer_cast<IRelogNode>(node_ptr_extracted);

	return node_ptr_extracted;
}

template<typename NodeType, typename FromNodeType>
librelogstd::synced_ptr<NodeType>
as_node(librelogstd::synced_ptr<FromNodeType> node)
{
	static_assert(!std::is_same_v<NodeType, FromNodeType>, "Converting to the same type is not allowed (call to as_node for no reason)");

	static_assert(std::derived_from<FromNodeType, IRelogNode>, "FromNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, FromNodeType>, "NodeType must be a FromNodeType");

	assert(CompileTypeToRelogNodeType<NodeType> == node->getType());

	return static_pointer_cast<NodeType>(node);
}

template<typename NodeType, typename FromNodeType>
librelogstd::synced_ptr<NodeType>
to_node(librelogstd::synced_ptr<FromNodeType> node)
{
	static_assert(!std::is_same_v<NodeType, FromNodeType>, "Converting to the same type is not allowed (call to to_node for no reason)");

	static_assert(std::derived_from<FromNodeType, IRelogNode>, "FromNodeType must be an IRelogNode");
	static_assert(std::derived_from<NodeType, IRelogNode>, "NodeType must be an IRelogNode");

	return dynamic_pointer_cast<NodeType>(node);
}

inline librelogstd::synced_ptr<librelog::scope::RelogScope>
IRelogNode::getScope()
{
	return librelogstd::synced_ptr{m_scope};
}

inline librelogstd::synced_ptr<librelog::symbol::RelogSymbolTable>
IRelogNode::getSymbolTable()
{
	return librelogstd::synced_ptr{m_symbol_table};
}

} // namespace librelog::ast
