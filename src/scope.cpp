#include "librelog/scope.hpp"

#include "librelog/symbol.hpp"

namespace librelog::scope
{

std::shared_ptr<RelogScope> shared_nullptr = nullptr;

LIBRELOG_SCOPE_SCOPE_ADMIT_VISITOR_FUNCTION(RelogScope);

LIBRELOG_SCOPE_SCOPE_GET_TYPE_FUNCTION(RelogScope);

RelogScope::RelogScope()
{
}

} // namespace librelog::scope
