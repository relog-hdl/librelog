#include "librelog/scope_table_link_visitor.hpp"

namespace librelog::scope
{

void
RelogTableLinkScopeVisitor::link(RelogScope& scope)
{
	if(m_symbol_table_stack.empty())
		scope.m_symbol_table->m_superior_ptr = librelog::symbol::shared_nullptr_table;
	else
		scope.m_symbol_table->m_superior_ptr = m_symbol_table_stack.top();
}

void
RelogTableLinkScopeVisitor::visit(RelogScope& scope)
{
	link(scope);

	pushStack(scope);
	scope.admitToChildren(*this);
	popStack();
}

} // namespace librelog::scope
