#pragma once

#include "ast_scope_identification_visitor.h"

#include <librelog/ast/ast.hpp>
#include <librelog/scope/scope.hpp>

#include <stack>

namespace librelog::ast
{

class RelogScopeIdentificationNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::stack<librelogstd::synced_ptr<librelog::scope::RelogScope>> m_scope_stack;

	protected:
		void enscopeRoot(IRelogNode& inciting_node);

		void enscope(IRelogNode& inciting_node);

		void enscopeNoSelf(IRelogNode& inciting_node);

		inline void descope();
};

} // namespace librelog::ast

#include "ast_scope_identification_visitor.hxx"
