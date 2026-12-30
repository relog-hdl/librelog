#pragma once

#include "ast_print_visitor.hpp"

namespace librelog::ast
{

inline void
RelogPrintNodeVisitor::pushTab()
{
	m_tabs.push_back('\t');
}

inline void
RelogPrintNodeVisitor::popTab()
{
	m_tabs.pop_back();
}

inline void
RelogPrintNodeVisitor::printTabs()
{
	m_o << m_tabs;
}

} // namespace librelog::ast
