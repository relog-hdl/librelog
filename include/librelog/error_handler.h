#pragma once

#include <librelog/ast/ast.h>

#include <functional>

namespace librelog
{

template<typename ErrorType>
struct DetailedError;

template<typename ErrorType>
using ErrorHandler = std::function<void(const librelog::ast::IRelogNode&, ErrorType)>;

} // namespace librelog
