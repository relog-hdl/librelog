#include "librelog/scope_link_visitor.hpp"

namespace librelog::scope
{

void
RelogLinkScopeVisitor::link(RelogScope& scope)
{
	if(m_link_stack.empty())
		scope.m_parent_ptr = librelog::scope::shared_nullptr;
	else
		scope.m_parent_ptr = m_link_stack.top();
}

void
RelogLinkScopeVisitor::visit(RelogScope& scope)
{
	link(scope);

	pushStack(scope);
	scope.admitToChildren(*this);
	popStack();
}

} // namespace librelog::scope
