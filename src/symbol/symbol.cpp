#include <librelog/symbol/symbol.hpp>

#include <librelog/ast/ast.hpp>

#include <algorithm>
#include <cassert>

namespace librelog::symbol
{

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
IRelogSymbol::setDeclaration(librelogstd::synced_ptr<librelog::ast::IRelogNode> declaration)
{
	m_declaration = declaration;
	m_scope = declaration->getScope();
}

void
IRelogSymbol::setContainer(librelogstd::synced_ptr<RelogSymbolTable> container)
{
	m_container = container;
}

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogModule);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogParameter);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogGenvar);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogEntity);

// clang-format off
RelogEntity::RelogEntity(
	librelogstd::synced_ptr<librelog::ast::IRelogType> type,
	std::string name
) :
	IRelogSymbol(name),
	m_type(type)
// clang-format on
{
}

const std::unordered_map<std::string, std::vector<librelogstd::synced_ptr<IRelogSymbol>>>&
RelogSymbolTable::getTable()
{
	return m_table;
}

void
RelogSymbolTable::insert(librelogstd::synced_ptr<IRelogSymbol> symbol)
{
	librelogstd::synced_ptr<RelogSymbolTable> symbol_table_ptr = m_self_ptr.lock();

	// a valid symbol table will always have a valid self_ptr
	assert(symbol_table_ptr);

	std::string& name = symbol->m_name;

	if(m_table.contains(name))
	{
		std::vector<librelogstd::synced_ptr<IRelogSymbol>>& vec = m_table[name];
		if(std::find(vec.begin(), vec.end(), symbol) == vec.end())
		{
			vec.push_back(symbol);
			symbol->setContainer(symbol_table_ptr);
		}
	}
	else
	{
		m_table[name] = std::vector<librelogstd::synced_ptr<IRelogSymbol>>{symbol};
		symbol->setContainer(symbol_table_ptr);
	}
}

void
RelogSymbolTable::remove(librelogstd::synced_ptr<IRelogSymbol> symbol)
{
	std::string& name = symbol->m_name;

	if(m_table.contains(name))
	{
		std::erase(m_table[name], symbol);
		symbol->setContainer(librelogstd::synced_ptr<RelogSymbolTable>{});
	}
}

void
RelogSymbolTable::reset(std::string& name)
{
	if(m_table.contains(name))
	{
		for(auto&& symbol : m_table[name])
			symbol->setContainer(librelogstd::synced_ptr<RelogSymbolTable>{});
	}

	m_table.erase(name);
}

// clang-format off
RelogSymbolTable::Iterator::Iterator(
	librelogstd::synced_ptr<RelogSymbolTable> table,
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

// clang-format off
RelogSymbolTable::Iterator::Iterator(
	librelogstd::synced_ptr<RelogSymbolTable> table,
	std::string& name,
	std::unordered_set<RelogSymbolType> filters,
	bool local
) :
	m_name(name),
	m_filters(std::move(filters)),
	m_local(local),
	m_filter(true),
	m_current_table(std::move(table))
// clang-format on
{
	skipInvalid();
}

RelogSymbolTable::Iterator::reference
RelogSymbolTable::Iterator::operator*()
{
	return m_current_table->m_table[m_name][m_index];
}

RelogSymbolTable::Iterator::pointer
RelogSymbolTable::Iterator::operator->()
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

		if(m_filter)
		{
			if(!m_filters.contains(m_current_table->m_table[m_name][m_index]->getType()))
			{
				m_index += 1;
				continue;
			}
		}

		break;

climb_hierarchy:
		// allowing a locked m_superior_ptr to live on without a check is fine here
		// because it will be checked before next loop iteration and later on for iterator validation
		m_current_table = m_local ? librelogstd::synced_ptr<RelogSymbolTable>{} : m_current_table->m_superior_ptr.lock();
		m_index = 0;
	}
}

RelogSymbolTable::Iterator
RelogSymbolTable::lookup(std::string& name, bool local)
{
	librelogstd::synced_ptr<RelogSymbolTable> symbol_table_ptr = m_self_ptr.lock();

	// a valid symbol table will always have a valid self_ptr
	assert(symbol_table_ptr);

	return Iterator(symbol_table_ptr, name, local);
}

RelogSymbolTable::Iterator
RelogSymbolTable::lookup(std::string& name, std::unordered_set<RelogSymbolType> filters, bool local)
{
	librelogstd::synced_ptr<RelogSymbolTable> symbol_table_ptr = m_self_ptr.lock();

	// a valid symbol table will always have a valid self_ptr
	assert(symbol_table_ptr);

	return Iterator(symbol_table_ptr, name, std::move(filters), local);
}

RelogSymbolTable::Iterator
RelogSymbolTable::end()
{
	return Iterator();
}

} // namespace librelog::symbol
