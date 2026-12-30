#pragma once

#include "scope_propagation.hpp"

#include <librelog/ast/ast.hpp>
#include <librelog/scope/scope.hpp>

#include <stack>

namespace librelog::ast::visitor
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

} // namespace librelog::ast::visitor

#include "scope_propagation.hxx"
