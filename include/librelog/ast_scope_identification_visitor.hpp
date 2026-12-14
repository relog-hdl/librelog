#pragma once

#include "ast_scope_identification_visitor.h"

#include "ast.hpp"

namespace librelog::ast
{

class RelogScopeIdentificationNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;
};

// TODO(Gleb Salmanov): Establish scopes for scope-opening nodes

// TODO(Gleb Salmanov): Link scopes back to their declarations

// TODO(Gleb Salmanov): Give parent scopes ownership of child scopes via shared_ptr

} // namespace librelog::ast

#include "ast_scope_identification_visitor.hxx"
