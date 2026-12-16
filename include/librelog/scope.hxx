#pragma once

#include "scope.hpp"

#include "temp_ptr.h"

#include <cassert>

namespace librelog::scope
{

template<typename ScopeType, typename... Args>
std::shared_ptr<RelogScope>
make_scope(Args&&... args)
{
	ScopeType* scope_ptr = new ScopeType(std::forward<Args>(args)...);
	std::shared_ptr<RelogScope> scope = std::shared_ptr<RelogScope>(reinterpret_cast<RelogScope*>(scope_ptr));
	scope->m_self_ptr = scope;
	return scope;
}

template<typename ScopeType>
librelogstd::temp_ptr<ScopeType>
as_scope(std::shared_ptr<RelogScope> scope)
{
	assert(CompileTypeToRelogScopeType<ScopeType> == scope->getType());
	RelogScope* scope_ptr_int = scope.get();
	ScopeType* scope_ptr_cast = reinterpret_cast<ScopeType*>(scope_ptr_int);
	librelogstd::temp_ptr<ScopeType> scope_ptr = librelogstd::temp_ptr<ScopeType>{scope_ptr_cast};
	return scope_ptr;
}

} // namespace librelog::scope
