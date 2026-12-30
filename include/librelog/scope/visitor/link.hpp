#pragma once

#include "link.h"

#include <librelog/scope/scope.hpp>

#include <stack>

namespace librelog::scope::visitor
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

} // namespace librelog::scope::visitor

#include "link.hxx"
