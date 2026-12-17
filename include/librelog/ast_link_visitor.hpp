#pragma once

#include "ast_link_visitor.h"

#include "ast.hpp"
#include "error_handler.hpp"

#include <stack>

namespace librelog::ast
{

class RelogLinkNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	public:
		enum LinkNodeVisitorError
		{
			UNINSTANTIABLE_NODE_ENC
		};

	protected:
		std::stack<std::shared_ptr<IRelogNode>> m_link_stack;
		ErrorHandler<LinkNodeVisitorError> m_err_handler;

	public:
		RelogLinkNodeVisitor(ErrorHandler<LinkNodeVisitorError> err_handler);

	protected:
		void linkRoot(IRelogNode& node);

		void link(IRelogNode& node);

		inline void pushStack(IRelogNode& node);

		inline void popStack();
};

} // namespace librelog::ast

#include "ast_link_visitor.hxx"
