#pragma once

#include "ast_name_resolution_visitor.h"

#include "ast.hpp"

namespace librelog::ast
{

class RelogNameResolutionNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;
};

} // namespace librelog::ast

#include "ast_name_resolution_visitor.hxx"
