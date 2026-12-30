#include <librelog/scope/visitor/print.hpp>

#include <librelog/ast/ast.hpp>
#include <librelog/scope/scope.hpp>
#include <librelog/symbol/symbol.hpp>

#include <cassert>

namespace librelog::scope::visitor
{

USING_LIBRELOG_AST_AST;
USING_LIBRELOG_AST_UTILS;

USING_LIBRELOG_SYMBOL_SYMBOLS;
USING_LIBRELOG_SYMBOL_UTILS;

// clang-format off
RelogPrintScopeVisitor::RelogPrintScopeVisitor(
	std::ostream& o
) :
	m_o(o)
// clang-format on
{
}

void
RelogPrintScopeVisitor::visit(RelogScope& scope)
{
	printTabs();

	m_o << "scope";

	librelogstd::synced_ptr<IRelogNode> declaration = scope.m_declaration.lock();

	// a valid scope should always have a valid declaration node pointer
	// (what is even the point of a scope that does not have a declaration node?)
	assert(declaration);

	m_o << '<';
	switch(declaration->getType())
	{
		case RelogNodeType::Type_RelogModuleDeclaration:
			m_o << "RelogModuleDeclaration";
			break;
		case RelogNodeType::Type_RelogModuleDefinition:
			m_o << "RelogModuleDefinition";
			break;
		case RelogNodeType::Type_RelogTopLevelStatementList:
			m_o << "RelogTopLevelStatementList";
			break;
		case RelogNodeType::Type_RelogStatementList:
			m_o << "RelogStatementList";
			break;
		case RelogNodeType::Type_RelogGenerate:
			m_o << "RelogGenerate";
			break;
		default:
			m_o << declaration->getType();
			break;
	}
	m_o << '>';

	if(declaration->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		m_o << ':';
		m_o << ' ';

		librelogstd::synced_ptr<RelogNamedType> decl_type_node = as_node<RelogModuleDeclaration>(declaration)->m_decl_type;
		std::string& type_name = decl_type_node->m_type_name;

		m_o << type_name;
	}
	else if(declaration->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		m_o << ':';
		m_o << ' ';

		librelogstd::synced_ptr<RelogNamedType> defn_type_node = as_node<RelogModuleDefinition>(declaration)->m_defn_type;
		std::string& type_name = defn_type_node->m_type_name;

		m_o << type_name;
	}

	m_o << '\n';

	pushTab();

	auto&& table = scope.m_symbol_table->getTable();

	for(const auto& [name, symbol_vector] : table)
	{
		for(auto&& symbol : symbol_vector)
		{
			printTabs();

			m_o << name;

			m_o << '<';
			switch(symbol->getType())
			{
				case RelogSymbolType::Type_RelogModule:
					m_o << "RelogModule";
					break;
				case RelogSymbolType::Type_RelogParameter:
					m_o << "RelogParameter";
					break;
				case RelogSymbolType::Type_RelogGenvar:
					m_o << "RelogGenvar";
					break;
				case RelogSymbolType::Type_RelogEntity:
					m_o << "RelogEntity";
					break;
				default:
					m_o << "UNKNOWN";
					break;
			}
			m_o << '>';

			m_o << '\n';
		}
	}

	scope.admitToChildren(*this);

	popTab();
}

} // namespace librelog::scope::visitor
