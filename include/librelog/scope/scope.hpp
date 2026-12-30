#pragma once

#include "scope.h"

#include <librelog/ast/ast.h>
#include <librelog/symbol/symbol.h>

#include <librelogstd/synced_ptr.hpp>

#include <memory>
#include <vector>

// clang-format off
#define LIBRELOG_SCOPE_MAKE_SCOPE_FRIEND_BOILERPLATE \
protected: \
	template<typename ScopeType, typename PtrScopeType, typename... Args> \
	friend librelogstd::synced_ptr<PtrScopeType> make_scope(Args&&... args);

#define LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE \
public: \
	void visit(librelog::scope::RelogScope& scope) override;

#define LIBRELOG_SCOPE_SCOPE_ADMIT_BOILERPLATE \
public: \
	void admit(librelog::scope::IRelogScopeVisitor& visitor) override; \
	\
	void admitToChildren(librelog::scope::IRelogScopeVisitor& visitor) override;

#define LIBRELOG_SCOPE_SCOPE_GET_TYPE_BOILERPLATE \
public: \
	librelog::scope::RelogScopeType getType() const override;

#define LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_FUNCTION(TYPE) \
void \
librelog::scope::TYPE::admit(librelog::scope::IRelogScopeVisitor& visitor) \
{ \
	visitor.visit(*this); \
}

#define LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(TYPE) \
void \
librelog::scope::TYPE::admitToChildren(librelog::scope::IRelogScopeVisitor& visitor)

#define LIBRELOG_SCOPE_SCOPE_GET_TYPE_FUNCTION(TYPE) \
librelog::scope::RelogScopeType \
librelog::scope::TYPE::getType() const \
{ \
	return librelog::scope::RelogScopeType::Type_##TYPE; \
}
// clang-format on

namespace librelog::scope
{

template<typename ScopeType, typename PtrScopeType = RelogScope, typename... Args>
librelogstd::synced_ptr<PtrScopeType>
make_scope(Args&&... args);

struct RelogScope
{
		LIBRELOG_SCOPE_MAKE_SCOPE_FRIEND_BOILERPLATE;

	public:
		librelogstd::weak_synced_ptr<RelogScope> m_parent_ptr;
		librelogstd::weak_synced_ptr<RelogScope> m_self_ptr;
		std::vector<librelogstd::synced_ptr<RelogScope>> m_children;

	public:
		librelogstd::weak_synced_ptr<librelog::ast::IRelogNode> m_declaration;

	public:
		librelogstd::synced_ptr<librelog::symbol::RelogSymbolTable> m_symbol_table;

	public:
		virtual ~RelogScope() = default;

	public:
		virtual void admit(IRelogScopeVisitor& visitor);

		virtual void admitToChildren(IRelogScopeVisitor& visitor);

		virtual RelogScopeType getType() const;

	protected:
		RelogScope();
};

struct IRelogScopeVisitor
{
	public:
		virtual ~IRelogScopeVisitor() = default;

	public:
		virtual void visit(RelogScope& scope) = 0;
};

} // namespace librelog::scope

#include "scope.hxx"
