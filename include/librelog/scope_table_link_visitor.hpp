#pragma once

#include "scope_table_link_visitor.h"

#include "scope.hpp"

namespace librelog::scope
{

class RelogTableLinkScopeVisitor final : public IRelogScopeVisitor
{
		LIBRELOG_SCOPE_VISITOR_VISIT_BOILERPLATE;
};

// TODO(Gleb Salmanov): Link symbol tables between each other

} // namespace librelog::scope

#include "scope_table_link_visitor.hxx"
