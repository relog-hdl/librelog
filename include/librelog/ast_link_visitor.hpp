#pragma once

#include "ast_link_visitor.h"

#include "ast.hpp"

#include <deque>

namespace librelog::ast
{

class RelogLinkNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::shared_ptr<IRelogNode> m_root;

	public:
		// clang-format off
		RelogLinkNodeVisitor(
			std::shared_ptr<IRelogNode> root
		);
		// clang-format on

	protected:
		std::deque<std::shared_ptr<IRelogNode>> m_link_stack;

		void linkRoot(IRelogNode& node);

		void link(IRelogNode& node);

		void pushStackAndVisit(std::shared_ptr<IRelogNode>& node);

		inline void popStack();
};

} // namespace librelog::ast

#include "ast_link_visitor.hxx"
