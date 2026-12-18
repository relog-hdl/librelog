#pragma once

#include "scope.hpp"

#include <cassert>

namespace librelog::scope
{

template<typename ScopeType, typename PtrScopeType, typename... Args>
std::shared_ptr<PtrScopeType>
make_scope(Args&&... args)
{
	static_assert(std::derived_from<PtrScopeType, RelogScope>, "PtrScopeType must be a RelogScope");
	static_assert(std::derived_from<ScopeType, PtrScopeType>, "ScopeType must be a PtrScopeType");

	// scope is explicitly constructed via new beacuse construtors
	// are protected and are not friends with shared_ptr
	ScopeType* scope_ptr = new ScopeType(std::forward<Args>(args)...);

	std::shared_ptr<ScopeType> scope = std::shared_ptr<ScopeType>(scope_ptr);
	scope->m_self_ptr = scope;

	return scope;
}

template<typename ScopeType, typename FromScopeType>
std::shared_ptr<ScopeType>
as_scope(std::shared_ptr<FromScopeType> scope)
{
	static_assert(!std::is_same_v<ScopeType, FromScopeType>, "Converting to the same type is not allowed (call to as_scope for no reason)");

	static_assert(std::derived_from<FromScopeType, RelogScope>, "FromScopeType must be a RelogScope");
	static_assert(std::derived_from<ScopeType, FromScopeType>, "ScopeType must be a FromScopeType");

	assert(CompileTypeToRelogScopeType<ScopeType> == scope->getType());

	return std::static_pointer_cast<ScopeType>(scope);
}

} // namespace librelog::scope
