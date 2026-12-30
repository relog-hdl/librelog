#pragma once

#include "scope_link_visitor.h"

#include <librelog/scope/scope.hpp>

#include <stack>

namespace librelog::scope
{

class RelogLinkScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::stack<librelogstd::synced_ptr<RelogScope>> m_link_stack;

	protected:
		void link(RelogScope& scope);

		inline void pushStack(RelogScope& scope);

		inline void popStack();
};

} // namespace librelog::scope

#include "scope_link_visitor.hxx"
