#pragma once

#include "print.hpp"

namespace librelog::scope::visitor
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

} // namespace librelog::scope::visitor
