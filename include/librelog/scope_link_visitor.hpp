#pragma once

#include "scope_link_visitor.h"

#include "scope.hpp"

namespace librelog::scope
{

class RelogLinkScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;
};

// TODO(Gleb Salmanov): Link child scopes to parent scopes via weak_ptr

} // namespace librelog::scope

#include "scope_link_visitor.hxx"
