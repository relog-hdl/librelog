#pragma once

#include "scope_print_visitor.h"

#include <librelog/scope/scope.hpp>

namespace librelog::scope
{

class RelogPrintScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::ostream& m_o;
		std::string m_tabs;

	public:
		RelogPrintScopeVisitor(std::ostream& o);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();
};

} // namespace librelog::scope

#include "scope_print_visitor.hxx"
