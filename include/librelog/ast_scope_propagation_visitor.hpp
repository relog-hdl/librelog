#pragma once

#include "ast_scope_propagation_visitor.hpp"

#include "ast.hpp"

#include "scope.hpp"

#include <stack>

namespace librelog::ast
{

class RelogScopePropagationNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::stack<librelogstd::synced_ptr<librelog::scope::RelogScope>> m_scope_stack;

	protected:
		void enscope(IRelogNode& inciting_node);

		void link(IRelogNode& node);

		inline void descope();
};

} // namespace librelog::ast

#include "ast_scope_propagation_visitor.hxx"
