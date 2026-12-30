#include <librelog/scope/visitor/table_link.hpp>

namespace librelog::scope::visitor
{

void
RelogTableLinkScopeVisitor::link(RelogScope& scope)
{
	if(!m_symbol_table_stack.empty())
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

} // namespace librelog::scope::visitor
