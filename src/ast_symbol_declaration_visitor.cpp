#include "librelog/ast_symbol_declaration_visitor.hpp"

#include "librelog/symbol.hpp"

#include <cassert>

// clang-format off
#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(TYPE) \
void \
RelogSymbolDeclarationNodeVisitor::visit(TYPE& node)


#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(TYPE) \
void \
RelogSymbolDeclarationNodeVisitor::visit(TYPE& node) \
{ \
	node.admitToChildren(*this); \
}

#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(TYPE) \
void \
RelogSymbolDeclarationNodeVisitor::visit(TYPE& node) \
{ \
}
// clang-format on

namespace librelog::ast
{

USING_LIBRELOG_SYMBOL_SYMBOLS;
USING_LIBRELOG_SYMBOL_UTILS;

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDeclaration)
{
	auto&& identifier_node = as_node<RelogIdentifier>(node.m_identifier);

	// clang-format off
	std::shared_ptr<IRelogSymbol> symbol
		= symbol::make_symbol<RelogModule>(
			identifier_node->m_identifier
		);
	// clang-format on

	symbol->setDeclaration(node.m_self_ptr.lock());
	node.m_symbol = symbol;

	identifier_node->m_symbol = symbol;

	node.getSymbolTable()->insert(symbol->m_name, symbol);

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDefinition)
{
	auto&& identifier_node = as_node<RelogIdentifier>(node.m_identifier);

	// clang-format off
	std::shared_ptr<IRelogSymbol> symbol
		= symbol::make_symbol<RelogModule>(
			identifier_node->m_identifier
		);
	// clang-format on

	symbol->setDeclaration(node.m_self_ptr.lock());
	node.m_symbol = symbol;

	identifier_node->m_symbol = symbol;

	node.getSymbolTable()->insert(symbol->m_name, symbol);

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleParameterDeclaration)
{
	auto&& identifier_node = as_node<RelogIdentifier>(node.m_identifier);

	// clang-format off
	std::shared_ptr<IRelogSymbol> symbol
		= symbol::make_symbol<RelogParameter>(
			identifier_node->m_identifier
		);
	// clang-format on

	symbol->setDeclaration(node.m_self_ptr.lock());
	node.m_symbol = symbol;

	identifier_node->m_symbol = symbol;

	std::shared_ptr<IRelogNode> module_node = node.m_parent_ptr.lock();

	if(module_node->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		auto&& module_decl = as_node<RelogModuleDeclaration>(module_node);
		auto&& module_symbol = as_symbol<RelogModule>(module_decl->m_symbol);
		module_symbol->m_parameters.push_back(symbol);
	}
	else if(module_node->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		auto&& module_defn = as_node<RelogModuleDefinition>(module_node);
		auto&& module_symbol = as_symbol<RelogModule>(module_defn->m_symbol);
		module_symbol->m_parameters.push_back(symbol);

		auto&& module_body = as_node<RelogStatementList>(module_defn->m_body);
		module_body->getSymbolTable()->insert(symbol->m_name, symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleConnectionDeclaration)
{
	std::shared_ptr<IRelogSymbol> symbol;

	auto&& identifier_node = as_node<RelogIdentifier>(node.m_identifier);
	auto&& identifier = identifier_node->m_identifier;

	auto&& type_node = node.m_type;

	bool logic = false;

	if(type_node->getType() == Type_RelogLogicType)
	{
		logic = true;

		// clang-format off
		RelogLogic::LogicType type
			= static_cast<RelogLogic::LogicType>(
				as_node<RelogLogicType>(type_node)->m_type
			);

		symbol = make_symbol<RelogLogic>(
			type,
			identifier
		);
		// clang-format on
	}
	else if(type_node->getType() == Type_RelogNamedType)
	{
		// clang-format off
		symbol = make_symbol<RelogReference>(
			as_node<RelogNamedType>(type_node),
			identifier
		);
		// clang-format on
	}

	symbol->setDeclaration(node.m_self_ptr.lock());
	node.m_symbol = symbol;

	identifier_node->m_symbol = symbol;

	if(logic)
	{
		auto&& logic_symbol = as_symbol<RelogLogic>(symbol);

		switch(node.m_direction)
		{
			case RelogModuleConnectionDeclaration::ConnectionDirection::IN:
				logic_symbol->m_direction = RelogLogic::LogicDirection::IN;
				break;
			case RelogModuleConnectionDeclaration::ConnectionDirection::OUT:
				logic_symbol->m_direction = RelogLogic::LogicDirection::OUT;
				break;
			case RelogModuleConnectionDeclaration::ConnectionDirection::IO:
				logic_symbol->m_direction = RelogLogic::LogicDirection::IO;
				break;
			default:
				break;
		}
	}

	std::shared_ptr<IRelogNode> module_node = node.m_parent_ptr.lock();

	if(module_node->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		auto&& module_decl = as_node<RelogModuleDeclaration>(module_node);
		auto&& module_symbol = as_symbol<RelogModule>(module_decl->m_symbol);
		module_symbol->m_connections.push_back(symbol);
	}
	else if(module_node->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		auto&& module_defn = as_node<RelogModuleDefinition>(module_node);
		auto&& module_symbol = as_symbol<RelogModule>(module_defn->m_symbol);
		module_symbol->m_connections.push_back(symbol);

		auto&& module_body = as_node<RelogStatementList>(module_defn->m_body);
		module_body->getSymbolTable()->insert(symbol->m_name, symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleConnectionDeclarationAssignment)
{
	this->visit(static_cast<RelogModuleConnectionDeclaration&>(node));
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogStatementList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogTopLevelStatementList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogIfConditional);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchConditional);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchCase);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogWhileLoop);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogForLoop);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvent);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvery);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifier);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignal);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignalEdge);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierInit);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierAuto);
#pragma GCC diagnostic pop

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogRepeat);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogGenerate);

// TODO(Gleb Salmanov): treat module instantiation as named reference declaration
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleInstantiation);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleParameterNamed);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleConnectionNamed);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDelayStatement);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogDeclarationList)
{
	auto&& type_node = node.m_type;

	std::shared_ptr<IRelogNode> identifier_node;
	std::shared_ptr<IRelogSymbol> symbol;

	for(auto&& declaration : node.m_declarations)
	{
		identifier_node = nullptr;

		switch(declaration->getType())
		{
			case RelogNodeType::Type_RelogIdentifier:
				identifier_node = declaration;
				break;
			case RelogNodeType::Type_RelogDeclarationAssignment:
				identifier_node = as_node<RelogDeclarationAssignment>(declaration)->m_lvalue;
				break;
			case RelogNodeType::Type_RelogModifiedValue:
				identifier_node = as_node<RelogModifiedValue>(declaration)->m_value;
				break;
			default:
				break;
		}

		assert(identifier_node);
		assert(identifier_node->getType() == Type_RelogIdentifier);

		auto&& identifier = as_node<RelogIdentifier>(identifier_node)->m_identifier;

		if(type_node->getType() == Type_RelogLogicType)
		{
			// clang-format off
			RelogLogic::LogicType type
				= static_cast<RelogLogic::LogicType>(
					as_node<RelogLogicType>(type_node)->m_type
				);

			symbol = make_symbol<RelogLogic>(
				type,
				identifier
			);
			// clang-format on
		}
		else if(type_node->getType() == Type_RelogNamedType)
		{

			// clang-format off
			symbol = make_symbol<RelogReference>(
				as_node<RelogNamedType>(type_node),
				identifier
			);
			// clang-format on
		}

		symbol->setDeclaration(declaration);
		as_node<RelogIdentifier>(identifier_node)->m_symbol = symbol;

		node.getSymbolTable()->insert(symbol->m_name, symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogLoopAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDeclarationAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSelect);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBitSelect);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogPartSelect);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogConcatenation);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogReplication);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModifiedValue);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifier);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierDelay);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierRepeated);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogUnaryOperator);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBinaryOperator);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogTernaryConditional);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogLogicType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNamedType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogIdentifier);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberUnsigned);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberBased);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberReal);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogString);
#pragma GCC diagnostic pop

} // namespace librelog::ast
