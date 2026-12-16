#pragma once

#include "symbol.h"

#include "ast.h"
#include "scope.h"
#include "temp_ptr.h"

#include <memory>
#include <unordered_map>
#include <vector>

// clang-format off
#define USING_LIBRELOG_SYMBOL_UTILS \
	using librelogstd::temp_ptr; \
	using librelog::symbol::make_symbol; \
	using librelog::symbol::as_symbol;

#define LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE \
protected: \
	template<typename SymbolType, typename... Args> \
	friend std::shared_ptr<IRelogSymbol> make_symbol(Args&&... args);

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

struct IRelogSymbol
{
	public:
		std::weak_ptr<RelogSymbolTable> m_container;
		std::weak_ptr<IRelogSymbol> m_self_ptr;

	public:
		std::weak_ptr<librelog::scope::RelogScope> m_scope;
		std::weak_ptr<librelog::ast::IRelogNode> m_declaration;

	public:
		virtual ~IRelogSymbol() = default;

		virtual RelogSymbolType getType() const;

	protected:
		IRelogSymbol() = default;
		// root symbol type, do not construct
};

struct RelogModule final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	protected:
		RelogModule() = default;
};

struct RelogReference final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	protected:
		RelogReference() = default;
};

struct RelogLogic final : public IRelogSymbol
{
		LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_BOILERPLATE;
		LIBRELOG_SYMBOL_MAKE_SYMBOL_FRIEND_BOILERPLATE;

	protected:
		RelogLogic() = default;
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

	protected:
		RelogSymbolTable() = default;

		template<typename... Args>
		friend std::shared_ptr<RelogSymbolTable> make_symbol_table(Args&&... args);
};

} // namespace librelog::symbol

#include "symbol.hxx"
