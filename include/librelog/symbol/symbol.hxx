#pragma once

#include "symbol.hpp"

#include <cassert>

namespace librelog::symbol
{

template<typename... Args>
librelogstd::synced_ptr<RelogSymbolTable>
make_symbol_table(Args&&... args)
{
	// symbol table is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	RelogSymbolTable* symbol_table_ptr = new RelogSymbolTable(std::forward<Args>(args)...);

	librelogstd::synced_ptr<RelogSymbolTable> symbol_table = librelogstd::synced_ptr<RelogSymbolTable>{symbol_table_ptr};
	symbol_table->m_self_ptr = symbol_table;

	return symbol_table;
}

template<typename SymbolType, typename PtrSymbolType, typename... Args>
librelogstd::synced_ptr<PtrSymbolType>
make_symbol(Args&&... args)
{
	static_assert(std::derived_from<PtrSymbolType, IRelogSymbol>, "PtrSymbolType must be an IRelogSymbol");
	static_assert(std::derived_from<SymbolType, PtrSymbolType>, "SymbolType must be a PtrSymbolType");

	// symbol is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	SymbolType* symbol_ptr = new SymbolType(std::forward<Args>(args)...);

	librelogstd::synced_ptr<SymbolType> symbol = librelogstd::synced_ptr<SymbolType>(symbol_ptr);
	symbol->m_self_ptr = symbol;

	return symbol;
}

template<typename SymbolType, typename FromSymbolType>
librelogstd::synced_ptr<SymbolType>
as_symbol(librelogstd::synced_ptr<FromSymbolType> symbol)
{
	static_assert(!std::is_same_v<SymbolType, FromSymbolType>, "Converting to the same type is not allowed (call to as_symbol for no reason)");

	static_assert(std::derived_from<FromSymbolType, IRelogSymbol>, "FromSymbolType must be an IRelogSymbol");
	static_assert(std::derived_from<SymbolType, FromSymbolType>, "ScopeType must be a FromSymbolType");

	assert(CompileTypeToRelogSymbolType<SymbolType> == symbol->getType());

	return static_pointer_cast<SymbolType>(symbol);
}

inline librelogstd::weak_synced_ptr<RelogSymbolTable>
IRelogSymbol::getContainer()
{
	return m_container;
}

inline librelogstd::weak_synced_ptr<librelog::scope::RelogScope>
IRelogSymbol::getScope()
{
	return m_scope;
}

inline librelogstd::weak_synced_ptr<librelog::ast::IRelogNode>
IRelogSymbol::getDeclaration()
{
	return m_declaration;
}

} // namespace librelog::symbol
