#include "librelog/scope_table_print_visitor.hpp"

#include "librelog/ast.hpp"
#include "librelog/scope.hpp"
#include "librelog/symbol.hpp"

namespace librelog::scope
{

USING_LIBRELOG_AST_AST;
USING_LIBRELOG_AST_UTILS;

USING_LIBRELOG_SYMBOL_SYMBOLS;
USING_LIBRELOG_SYMBOL_UTILS;

// clang-format off
RelogTablePrintScopeVisitor::RelogTablePrintScopeVisitor(
	std::ostream& o
) :
	m_o(o)
// clang-format on
{
}

void
RelogTablePrintScopeVisitor::visit(RelogScope& scope)
{
	printTabs();

	m_o << "scope";

	auto&& scope_decl = scope.m_declaration.lock();

	m_o << '<';
	switch(scope_decl->getType())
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
		default:
			m_o << scope_decl->getType();
			break;
	}
	m_o << '>';

	if(scope_decl->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		m_o << ':';
		m_o << ' ';

		auto&& identifier_node = as_node<RelogModuleDeclaration>(scope_decl)->m_identifier;
		auto&& identifier = as_node<RelogIdentifier>(identifier_node)->m_identifier;

		m_o << identifier;
	}
	else if(scope_decl->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		m_o << ':';
		m_o << ' ';

		auto&& identifier_node = as_node<RelogModuleDeclaration>(scope_decl)->m_identifier;
		auto&& identifier = as_node<RelogIdentifier>(identifier_node)->m_identifier;

		m_o << identifier;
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
				case RelogSymbolType::Type_RelogReference:
					m_o << "RelogReference";
					break;
				case RelogSymbolType::Type_RelogParameter:
					m_o << "RelogParameter";
					break;
				case RelogSymbolType::Type_RelogLogic:
					m_o << "RelogLogic";
					break;
				default:
					m_o << "UNKNOWN";
					break;
			}
			m_o << '>';

			if(symbol->getType() == RelogSymbolType::Type_RelogModule)
			{
				auto&& s = as_symbol<RelogModule>(symbol);
			}
			else if(symbol->getType() == RelogSymbolType::Type_RelogReference)
			{
				auto&& s = as_symbol<RelogReference>(symbol);

				m_o << ':';
				m_o << ' ';

				m_o << s->m_type;
			}
			else if(symbol->getType() == RelogSymbolType::Type_RelogParameter)
			{
				auto&& s = as_symbol<RelogParameter>(symbol);
			}
			else if(symbol->getType() == RelogSymbolType::Type_RelogLogic)
			{
				auto&& s = as_symbol<RelogLogic>(symbol);

				m_o << ':';

				switch(s->m_type)
				{
					case RelogLogic::LogicType::REG:
						m_o << ' ';
						m_o << "reg";
						break;
					case RelogLogic::LogicType::WIRE:
						m_o << ' ';
						m_o << "wire";
						break;
					case RelogLogic::LogicType::UNK:
						m_o << ' ';
						m_o << "unknown";
						break;
					default:
						m_o << ' ';
						m_o << "CORRUPTED";
						break;
				}

				switch(s->m_direction)
				{
					case RelogLogic::LogicDirection::IN:
						m_o << ' ';
						m_o << "in";
						break;
					case RelogLogic::LogicDirection::OUT:
						m_o << ' ';
						m_o << "out";
						break;
					case RelogLogic::LogicDirection::IO:
						m_o << ' ';
						m_o << "io";
						break;
					case RelogLogic::LogicDirection::NONDIRECTIONAL:
						m_o << ' ';
						m_o << "(non-directional)";
						break;
					default:
						m_o << ' ';
						m_o << "(DIRECTION CORRUPTED)";
						break;
				}
			}

			m_o << '\n';
		}
	}

	scope.admitToChildren(*this);

	popTab();
}

} // namespace librelog::scope
