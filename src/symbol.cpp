#include "librelog/symbol.hpp"

#include "librelog/ast.hpp"

namespace librelog::symbol
{

std::shared_ptr<RelogSymbolTable> shared_nullptr_table = nullptr;

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(IRelogSymbol);

// clang-format off
IRelogSymbol::IRelogSymbol(
	std::string name
) :
	m_name(name)
// clang-format on
{
}

void
IRelogSymbol::setDeclaration(std::shared_ptr<librelog::ast::IRelogNode> declaration)
{
	m_declaration = declaration;
	m_scope = declaration->getScope();
}

void
IRelogSymbol::setContainer(std::shared_ptr<RelogSymbolTable> container)
{
	m_container = container;
}

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogModule);

// clang-format off
RelogModule::RelogModule(
	std::string name
) :
	IRelogSymbol(name)
// clang-format on
{
}

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogReference);

// clang-format off
RelogReference::RelogReference(
	std::string type,
	std::string name
) :
	IRelogSymbol(name),
	m_type(type)
// clang-format on
{
}

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogParameter);

// clang-format off
RelogParameter::RelogParameter(
	std::string name
) :
	IRelogSymbol(name)
// clang-format on
{
}

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogLogic);

// clang-format off
RelogLogic::RelogLogic(
	LogicType type,
	std::string name
) :
	IRelogSymbol(name),
	m_type(type)
// clang-format on
{
}

} // namespace librelog::symbol
