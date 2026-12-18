#include "librelog/scope_print_visitor.hpp"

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

		std::shared_ptr<RelogIdentifier> identifier_node = as_node<RelogModuleDeclaration>(scope_decl)->m_identifier;
		std::string& identifier = identifier_node->m_identifier;

		m_o << identifier;
	}
	else if(scope_decl->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		m_o << ':';
		m_o << ' ';

		std::shared_ptr<RelogIdentifier> identifier_node = as_node<RelogModuleDeclaration>(scope_decl)->m_identifier;
		std::string& identifier = identifier_node->m_identifier;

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

				auto&& type_node = s->m_type.lock();

				if(type_node->getType() == RelogNodeType::Type_RelogNamedType)
					m_o << as_node<RelogNamedType>(type_node)->m_type_name;
				else
					m_o << "(unknown type node)";
			}
			else if(symbol->getType() == RelogSymbolType::Type_RelogParameter)
			{
				auto&& s = as_symbol<RelogParameter>(symbol);
			}
			else if(symbol->getType() == RelogSymbolType::Type_RelogLogic)
			{
				auto&& s = as_symbol<RelogLogic>(symbol);

				m_o << ':';

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
				switch(s->m_type)
				{
					case RelogLogic::LogicType::WIRE:
						m_o << ' ';
						m_o << "wire";
						break;
					case RelogLogic::LogicType::WAND:
						m_o << ' ';
						m_o << "wand";
						break;
					case RelogLogic::LogicType::WOR:
						m_o << ' ';
						m_o << "wor";
						break;
					case RelogLogic::LogicType::TRI:
						m_o << ' ';
						m_o << "tri";
						break;
					case RelogLogic::LogicType::TRIAND:
						m_o << ' ';
						m_o << "triand";
						break;
					case RelogLogic::LogicType::TRIOR:
						m_o << ' ';
						m_o << "trior";
						break;
					case RelogLogic::LogicType::TRI0:
						m_o << ' ';
						m_o << "tri0";
						break;
					case RelogLogic::LogicType::TRI1:
						m_o << ' ';
						m_o << "tri1";
						break;
					case RelogLogic::LogicType::SUPPLY0:
						m_o << ' ';
						m_o << "supply0";
						break;
					case RelogLogic::LogicType::SUPPLY1:
						m_o << ' ';
						m_o << "supply1";
						break;
					case RelogLogic::LogicType::REG:
						m_o << ' ';
						m_o << "reg";
						break;
				}
#pragma GCC diagnostic pop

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
