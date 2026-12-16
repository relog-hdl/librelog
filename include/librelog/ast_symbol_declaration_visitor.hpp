#pragma once

#include "ast_symbol_declaration_visitor.h"

#include "ast.hpp"

namespace librelog::ast
{

class RelogSymbolDeclarationNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;
};

} // namespace librelog::ast

#include "ast_symbol_declaration_visitor.hxx"
