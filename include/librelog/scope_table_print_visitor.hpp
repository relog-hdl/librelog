#pragma once

#include "scope_table_print_visitor.h"

#include "scope.hpp"

namespace librelog::scope
{

class RelogTablePrintScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::ostream& m_o;
		std::string m_tabs;

	public:
		RelogTablePrintScopeVisitor(std::ostream& o);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();
};

} // namespace librelog::scope

#include "scope_table_print_visitor.hxx"
