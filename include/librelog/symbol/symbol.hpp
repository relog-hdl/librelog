#pragma once

#include "symbol.h"

#include <librelog/ast/ast.h>
#include <librelog/scope/scope.h>

#include <librelog/constants.h>

#include <librelogstd/synced_ptr.hpp>

#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// clang-format off
#define USING_LIBRELOG_SYMBOL_UTILS \
	using librelog::symbol::make_symbol; \
	using librelog::symbol::as_symbol;

#define LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE \
protected: \
	template<typename SymbolType, typename PtrSymbolType, typename... Args> \
	friend librelogstd::synced_ptr<PtrSymbolType> make_symbol(Args&&... args);

#define LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE \
public: \
	librelog::symbol::RelogSymbolType getType() const override;

#define LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(TYPE) \
librelog::symbol::RelogSymbolType \
librelog::symbol::TYPE::getType() const \
{ \
	return librelog::symbol::RelogSymbolType::Type_##TYPE; \
}
// clang-format on

namespace librelog::symbol
{

template<typename SymbolType, typename PtrSymbolType = IRelogSymbol, typename... Args>
librelogstd::synced_ptr<PtrSymbolType>
make_symbol(Args&&... args);

struct IRelogSymbol
{
	public:
		librelogstd::weak_synced_ptr<IRelogSymbol> m_self_ptr;

	protected:
		librelogstd::weak_synced_ptr<RelogSymbolTable> m_container;

	protected:
		librelogstd::weak_synced_ptr<librelog::scope::RelogScope> m_scope;
		librelogstd::weak_synced_ptr<librelog::ast::IRelogNode> m_declaration;
		// invariant: scope must match declaration scope

	public:
		std::string m_name;

	public:
		virtual ~IRelogSymbol() = default;

		virtual RelogSymbolType getType() const;

	protected:
		IRelogSymbol(std::string name);
		// root symbol type, do not construct

	public:
		inline librelogstd::weak_synced_ptr<librelog::scope::RelogScope> getScope();

		inline librelogstd::weak_synced_ptr<librelog::ast::IRelogNode> getDeclaration();

		void setDeclaration(librelogstd::synced_ptr<librelog::ast::IRelogNode> declaraion);

	public:
		inline librelogstd::weak_synced_ptr<RelogSymbolTable> getContainer();

	protected:
		void setContainer(librelogstd::synced_ptr<RelogSymbolTable> container);
		// setContainer is maintained by RelogSymbolTable

		friend RelogSymbolTable;
};

struct RelogModule final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	public:
		std::vector<librelogstd::synced_ptr<RelogParameter>> m_parameters;
		std::vector<librelogstd::synced_ptr<RelogEntity>> m_connections;

	public:
		librelogstd::weak_synced_ptr<librelog::ast::IRelogNode> m_definition;

	protected:
		using IRelogSymbol::IRelogSymbol;
};

struct RelogParameter final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	protected:
		using IRelogSymbol::IRelogSymbol;
};

struct RelogGenvar final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	protected:
		using IRelogSymbol::IRelogSymbol;
};

/* In Verilog, types come down to 'nets' (such as `wire`) and 'variables'
   (such as `reg`). The most natural combined term for these is 'signals'.
   Relog, however, allows C++-style named types, 'named references',
   necessitating a new combined term. This term is 'entities'.           */

/* An entity always has a type. */

struct RelogEntity : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	public:
		librelogstd::weak_synced_ptr<librelog::ast::IRelogType> m_type;

	public:
		virtual ~RelogEntity() = default;

	protected:
		RelogEntity(librelogstd::synced_ptr<librelog::ast::IRelogType> type, std::string name);
};

class RelogSymbolTable final
{
	public:
		/* As symbol tables do not hold ownership of each other, instead
		   relying on scopes for ownership, the word 'parent' cannot be used
		   to describe relationships between tables. The word 'superior'
		   (as in antonym of 'subordinate') is therefore used here.          */

		librelogstd::weak_synced_ptr<RelogSymbolTable> m_superior_ptr;
		librelogstd::weak_synced_ptr<RelogSymbolTable> m_self_ptr;

	protected:
		std::unordered_map<std::string, std::vector<librelogstd::synced_ptr<IRelogSymbol>>> m_table;

	public:
		const std::unordered_map<std::string, std::vector<librelogstd::synced_ptr<IRelogSymbol>>>& getTable();

		void insert(librelogstd::synced_ptr<IRelogSymbol> symbol);

		void remove(librelogstd::synced_ptr<IRelogSymbol> symbol);

		void reset(std::string& name);

	public:
		class Iterator final
		{
			public:
				// clang-format off
				using iterator_category = std::forward_iterator_tag;
				using value_type        = librelogstd::synced_ptr<IRelogSymbol>;
				using difference_type   = std::ptrdiff_t;
				using pointer           = librelogstd::synced_ptr<IRelogSymbol>*;
				using reference         = librelogstd::synced_ptr<IRelogSymbol>&;
				// clang-format on

				Iterator() = default;

				explicit Iterator(librelogstd::synced_ptr<RelogSymbolTable> table, std::string& name, bool local);

				explicit Iterator(librelogstd::synced_ptr<RelogSymbolTable> table, std::string& name, std::unordered_set<RelogSymbolType> filters, bool local);

				reference operator*();

				pointer operator->();

				Iterator& operator++();

				Iterator operator++(int);

				friend bool
				operator==(const Iterator& lhs, const Iterator& rhs)
				{
					if(!lhs.m_current_table && !rhs.m_current_table)
						return true;
					return lhs.m_name == rhs.m_name
						   && lhs.m_current_table == rhs.m_current_table
						   && lhs.m_index == rhs.m_index
						   && lhs.m_local == rhs.m_local
						   && lhs.m_filter == rhs.m_filter
						   && lhs.m_filters == rhs.m_filters;
				}

			protected:
				std::string m_name;
				std::unordered_set<RelogSymbolType> m_filters;
				bool m_local;
				bool m_filter = false;

			protected:
				librelogstd::synced_ptr<RelogSymbolTable> m_current_table = nullptr;
				std::size_t m_index = 0;

				void skipInvalid();
		};

		Iterator lookup(std::string& name, bool local = false);

		Iterator lookup(std::string& name, std::unordered_set<RelogSymbolType> filters, bool local = false);

		Iterator end();

	protected:
		RelogSymbolTable() = default;

		template<typename... Args>
		friend librelogstd::synced_ptr<RelogSymbolTable> make_symbol_table(Args&&... args);
};

} // namespace librelog::symbol

#include "symbol.hxx"
