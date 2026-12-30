#pragma once

#include "ast_print_visitor.h"

#include <librelog/ast/ast.hpp>

namespace librelog::ast
{

class RelogPrintNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::ostream& m_o;
		std::string m_tabs;

	public:
		RelogPrintNodeVisitor(std::ostream& o);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();
};

} // namespace librelog::ast

#include "ast_print_visitor.hxx"
