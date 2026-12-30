#include <librelog/scope/visitor/link.hpp>

namespace librelog::scope::visitor
{

void
RelogLinkScopeVisitor::link(RelogScope& scope)
{
	if(!m_link_stack.empty())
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

} // namespace librelog::scope::visitor
