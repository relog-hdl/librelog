#pragma once

#include "symbol.hpp"

#include "temp_ptr.h"

#include <cassert>

namespace librelog::symbol
{

template<typename... Args>
std::shared_ptr<RelogSymbolTable>
make_symbol_table(Args&&... args)
{
	RelogSymbolTable* symbol_table_ptr = new RelogSymbolTable(std::forward<Args>(args)...);
	std::shared_ptr<RelogSymbolTable> symbol_table = std::shared_ptr<RelogSymbolTable>{symbol_table_ptr};
	symbol_table->m_self_ptr = symbol_table;
	return symbol_table;
}

template<typename SymbolType, typename... Args>
std::shared_ptr<IRelogSymbol>
make_symbol(Args&&... args)
{
	SymbolType* symbol_ptr = new SymbolType(std::forward<Args>(args)...);
	std::shared_ptr<IRelogSymbol> symbol = std::shared_ptr<IRelogSymbol>(reinterpret_cast<IRelogSymbol*>(symbol_ptr));
	symbol->m_self_ptr = symbol;
	return symbol;
}

template<typename SymbolType>
librelogstd::temp_ptr<SymbolType>
as_symbol(std::shared_ptr<IRelogSymbol> symbol)
{
	assert(CompileTypeToRelogSymbolType<SymbolType> == symbol->getType());
	IRelogSymbol* symbol_ptr_int = symbol.get();
	SymbolType* symbol_ptr_cast = reinterpret_cast<SymbolType*>(symbol_ptr_int);
	librelogstd::temp_ptr<SymbolType> symbol_ptr = librelogstd::temp_ptr<SymbolType>{symbol_ptr_cast};
	return symbol_ptr;
}

inline std::weak_ptr<RelogSymbolTable>
IRelogSymbol::getContainer()
{
	return m_container;
}

inline std::weak_ptr<librelog::scope::RelogScope>
IRelogSymbol::getScope()
{
	return m_scope;
}

inline std::weak_ptr<librelog::ast::IRelogNode>
IRelogSymbol::getDeclaration()
{
	return m_declaration;
}

} // namespace librelog::symbol
