#pragma once

#include "symbol.h"

#include "ast.h"
#include "constants.h"
#include "scope.h"

#include <memory>
#include <unordered_map>
#include <vector>

// clang-format off
#define USING_LIBRELOG_SYMBOL_UTILS \
	using librelog::symbol::make_symbol; \
	using librelog::symbol::as_symbol;

#define LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE \
protected: \
	template<typename SymbolType, typename PtrSymbolType, typename... Args> \
	friend std::shared_ptr<PtrSymbolType> make_symbol(Args&&... args);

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

extern std::shared_ptr<RelogSymbolTable> shared_nullptr_table;

template<typename SymbolType, typename PtrSymbolType = IRelogSymbol, typename... Args>
std::shared_ptr<PtrSymbolType>
make_symbol(Args&&... args);

struct IRelogSymbol
{
	public:
		std::weak_ptr<IRelogSymbol> m_self_ptr;

	protected:
		std::weak_ptr<RelogSymbolTable> m_container;

	protected:
		std::weak_ptr<librelog::scope::RelogScope> m_scope;
		std::weak_ptr<librelog::ast::IRelogNode> m_declaration;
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
		inline std::weak_ptr<librelog::scope::RelogScope> getScope();

		inline std::weak_ptr<librelog::ast::IRelogNode> getDeclaration();

		void setDeclaration(std::shared_ptr<librelog::ast::IRelogNode> declaraion);

	public:
		inline std::weak_ptr<RelogSymbolTable> getContainer();

	protected:
		void setContainer(std::shared_ptr<RelogSymbolTable> container);
		// setContainer is maintained by RelogSymbolTable

		friend RelogSymbolTable;
};

struct RelogModule final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	public:
		std::vector<std::shared_ptr<IRelogSymbol>> m_parameters;
		std::vector<std::shared_ptr<IRelogSymbol>> m_connections;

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

struct IRelogEntity : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogEntity() = default;

	protected:
		using IRelogSymbol::IRelogSymbol;
};

struct RelogLogic final : public IRelogEntity
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	public:
		enum LogicType
		{
			WIRE = RELOG_LOGIC_TYPE_START,
			WAND,
			WOR,
			TRI,
			TRIAND,
			TRIOR,
			TRI0,
			TRI1,
			SUPPLY0,
			SUPPLY1,
			REG
		};

	public:
		enum LogicDirection
		{
			IN,
			OUT,
			IO,
			NONDIRECTIONAL
		};

	public:
		LogicType m_type;
		LogicDirection m_direction = LogicDirection::NONDIRECTIONAL;

	protected:
		RelogLogic(LogicType type, std::string name);
};

struct RelogReference final : public IRelogEntity
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	public:
		std::weak_ptr<librelog::ast::IRelogType> m_type;

	protected:
		RelogReference(std::shared_ptr<librelog::ast::IRelogType> type, std::string name);
};

class RelogSymbolTable final
{
	public:
		/* As symbol tables do not hold ownership of each other, instead
		   relying on scopes for ownership, the word 'parent' cannot be used
		   to describe relationships between tables. The word 'superior'
		   (as in antonym of 'subordinate') is therefore used here.          */

		std::weak_ptr<RelogSymbolTable> m_superior_ptr;
		std::weak_ptr<RelogSymbolTable> m_self_ptr;

	protected:
		std::unordered_map<std::string, std::vector<std::shared_ptr<IRelogSymbol>>> m_table;

	public:
		const std::unordered_map<std::string, std::vector<std::shared_ptr<IRelogSymbol>>>& getTable();

		void insert(std::string& name, std::shared_ptr<IRelogSymbol> symbol);

		void remove(std::string& name, std::shared_ptr<IRelogSymbol> symbol);

		void reset(std::string& name);

	public:
		class Iterator final
		{
			public:
				// clang-format off
				using iterator_category = std::forward_iterator_tag;
				using value_type        = std::shared_ptr<IRelogSymbol>;
				using difference_type   = std::ptrdiff_t;
				using pointer           = std::shared_ptr<IRelogSymbol>*;
				using reference         = std::shared_ptr<IRelogSymbol>&;
				// clang-format on

				Iterator() = default;

				explicit Iterator(std::shared_ptr<RelogSymbolTable> table, std::string& name, bool local);

				reference operator*() const;

				pointer operator->() const;

				Iterator& operator++();

				Iterator operator++(int);

				friend bool
				operator==(const Iterator& lhs, const Iterator& rhs)
				{
					if(!lhs.m_current_table && !rhs.m_current_table)
						return true;
					return lhs.m_name == rhs.m_name && lhs.m_current_table == rhs.m_current_table && lhs.m_index == rhs.m_index;
				}

			protected:
				std::string m_name;
				bool m_local;

			protected:
				std::shared_ptr<RelogSymbolTable> m_current_table = nullptr;
				std::size_t m_index = 0;

				void skipInvalid();
		};

		Iterator lookup(std::string& name, bool local = false);

		Iterator end();

	protected:
		RelogSymbolTable() = default;

		template<typename... Args>
		friend std::shared_ptr<RelogSymbolTable> make_symbol_table(Args&&... args);
};

} // namespace librelog::symbol

#include "symbol.hxx"
