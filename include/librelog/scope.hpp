#pragma once

#include "scope.h"

#include "ast.h"
#include "symbol.h"

#include <memory>
#include <vector>

// clang-format off
#define LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE \
public: \
	void visit(librelog::scope::RelogScope& scope) override;

#define LIBRELOG_SCOPE_SCOPE_ADMIT_BOILERPLATE \
public: \
	void admit(librelog::scope::IRelogScopeVisitor& visitor) override;

#define LIBRELOG_SCOPE_SCOPE_GET_TYPE_BOILERPLATE \
public: \
	librelog::scope::RelogScopeType getType() const override;

#define LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_FUNCTION(TYPE) \
void \
librelog::scope::TYPE::admit(librelog::scope::IRelogScopeVisitor& visitor) \
{ \
	visitor.visit(*this); \
}

#define LIBRELOG_SCOPE_SCOPE_GET_TYPE_FUNCTION(TYPE) \
librelog::scope::RelogScopeType \
librelog::scope::TYPE::getType() const \
{ \
	return librelog::scope::RelogScopeType::Type_##TYPE; \
}
// clang-format on

namespace librelog::scope
{

extern std::shared_ptr<RelogScope> shared_nullptr;

struct RelogScope
{
	public:
		std::weak_ptr<RelogScope> m_parent_ptr;
		std::weak_ptr<RelogScope> m_self_ptr;
		std::vector<std::shared_ptr<RelogScope>> m_children;

	public:
		std::weak_ptr<librelog::ast::IRelogNode> m_declaration;

	public:
		std::shared_ptr<librelog::symbol::RelogSymbolTable> m_symbol_table;

	public:
		virtual ~RelogScope() = default;

	public:
		RelogScope() = default;

		virtual void admit(IRelogScopeVisitor& visitor);

		virtual RelogScopeType getType() const;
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
