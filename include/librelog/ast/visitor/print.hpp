#pragma once

#include "print.h"

#include <librelog/ast/ast.hpp>

namespace librelog::ast::visitor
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

} // namespace librelog::ast::visitor

#include "print.hxx"
