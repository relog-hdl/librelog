#include "librelog/symbol.hpp"

#include "librelog/ast.hpp"

#include <algorithm>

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
	std::shared_ptr<librelog::ast::IRelogType> type,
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

const std::unordered_map<std::string, std::vector<std::shared_ptr<IRelogSymbol>>>&
RelogSymbolTable::getTable()
{
	return m_table;
}

void
RelogSymbolTable::insert(std::string& name, std::shared_ptr<IRelogSymbol> symbol)
{
	if(m_table.contains(name))
	{
		std::vector<std::shared_ptr<IRelogSymbol>>& vec = m_table[name];
		if(std::find(vec.begin(), vec.end(), symbol) == vec.end())
		{
			vec.push_back(symbol);
			symbol->setContainer(m_self_ptr.lock());
		}
	}
	else
	{
		m_table[name] = std::vector<std::shared_ptr<IRelogSymbol>>{symbol};
		symbol->setContainer(m_self_ptr.lock());
	}
}

void
RelogSymbolTable::remove(std::string& name, std::shared_ptr<IRelogSymbol> symbol)
{
	if(m_table.contains(name))
	{
		std::erase(m_table[name], symbol);
		symbol->setContainer(shared_nullptr_table);
	}
}

void
RelogSymbolTable::reset(std::string& name)
{
	if(m_table.contains(name))
	{
		for(auto&& symbol : m_table[name])
			symbol->setContainer(shared_nullptr_table);
	}

	m_table.erase(name);
}

// clang-format off
RelogSymbolTable::Iterator::Iterator(
	std::shared_ptr<RelogSymbolTable> table,
	std::string& name,
	bool local
) :
	m_name(name),
	m_local(local),
	m_current_table(std::move(table))
// clang-format on
{
	skipInvalid();
}

RelogSymbolTable::Iterator::reference
RelogSymbolTable::Iterator::operator*() const
{
	return m_current_table->m_table[m_name][m_index];
}

RelogSymbolTable::Iterator::pointer
RelogSymbolTable::Iterator::operator->() const
{
	return &m_current_table->m_table[m_name][m_index];
}

RelogSymbolTable::Iterator&
RelogSymbolTable::Iterator::operator++()
{
	++m_index;
	skipInvalid();
	return *this;
}

RelogSymbolTable::Iterator
RelogSymbolTable::Iterator::operator++(int)
{
	Iterator tmp = *this;
	++(*this);
	return tmp;
}

void
RelogSymbolTable::Iterator::skipInvalid()
{
	while(m_current_table)
	{
		if(!m_current_table->m_table.contains(m_name))
			goto climb_hierarchy;

		if(m_index >= m_current_table->m_table[m_name].size())
			goto climb_hierarchy;

		break;

climb_hierarchy:
		m_current_table = m_local ? shared_nullptr_table : m_current_table->m_superior_ptr.lock();
		m_index = 0;
	}
}

RelogSymbolTable::Iterator
RelogSymbolTable::lookup(std::string& name, bool local)
{
	return Iterator(m_self_ptr.lock(), name, local);
}

RelogSymbolTable::Iterator
RelogSymbolTable::end()
{
	return Iterator();
}

} // namespace librelog::symbol
