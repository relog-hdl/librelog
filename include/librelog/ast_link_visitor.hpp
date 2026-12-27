#pragma once

#include "ast_link_visitor.h"

#include "ast.hpp"
#include "error_handler.hpp"
#include "synced_ptr.hpp"

#include <stack>

namespace librelog::ast
{

class RelogLinkNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::stack<librelogstd::synced_ptr<IRelogNode>> m_link_stack;

	protected:
		void linkRoot(IRelogNode& node);

		void link(IRelogNode& node);

		inline void pushStack(IRelogNode& node);

		inline void popStack();
};

} // namespace librelog::ast

#include "ast_link_visitor.hxx"
