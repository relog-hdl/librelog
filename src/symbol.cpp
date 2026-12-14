#include "librelog/symbol.hpp"

namespace librelog::symbol
{

std::shared_ptr<RelogSymbolTable> shared_nullptr_table = nullptr;

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(IRelogSymbol);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogModule);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogReference);

LIBRELOG_SYMBOL_SYMBOL_GET_TYPE_FUNCTION(RelogLogic);

} // namespace librelog::symbol
