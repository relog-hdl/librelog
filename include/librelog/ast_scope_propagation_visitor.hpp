#pragma once

#include "ast_scope_propagation_visitor.hpp"

#include "ast.hpp"

namespace librelog::ast
{

class RelogScopePropagationNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;
};

// TODO(Gleb Salmanov): Link nodes to nearest scopes & scope symbol tables

} // namespace librelog::ast

#include "ast_scope_propagation_visitor.hxx"
