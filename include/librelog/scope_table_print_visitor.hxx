#pragma once

#include "scope_table_print_visitor.hpp"

namespace librelog::scope
{

inline void
RelogTablePrintScopeVisitor::pushTab()
{
	m_tabs.push_back('\t');
}

inline void
RelogTablePrintScopeVisitor::popTab()
{
	m_tabs.pop_back();
}

inline void
RelogTablePrintScopeVisitor::printTabs()
{
	m_o << m_tabs;
}

} // namespace librelog::scope
