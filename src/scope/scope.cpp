#include <librelog/scope/scope.hpp>

#include <librelog/symbol/symbol.hpp>

namespace librelog::scope
{

LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_FUNCTION(RelogScope);

LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogScope)
{
	for(auto&& child : m_children)
		child->admit(visitor);
}

LIBRELOG_SCOPE_SCOPE_GET_TYPE_FUNCTION(RelogScope);

RelogScope::RelogScope()
{
	m_symbol_table = librelog::symbol::make_symbol_table();
}

} // namespace librelog::scope
