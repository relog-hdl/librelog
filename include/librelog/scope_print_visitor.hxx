#pragma once

#include "scope_print_visitor.hpp"

namespace librelog::scope
{

inline void
RelogPrintScopeVisitor::pushTab()
{
	m_tabs.push_back('\t');
}

inline void
RelogPrintScopeVisitor::popTab()
{
	m_tabs.pop_back();
}

inline void
RelogPrintScopeVisitor::printTabs()
{
	m_o << m_tabs;
}

} // namespace librelog::scope
