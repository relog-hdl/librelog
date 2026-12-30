#pragma once

#include <librelog/ast/ast.h>

#include <functional>
#include <string>

namespace librelog
{

template<typename ErrorType>
using ErrorHandler = std::function<void(const librelog::ast::IRelogNode&, ErrorType)>;

template<typename ErrorType>
struct DetailedError final
{
	public:
		ErrorType type;
		std::string detail;
};

} // namespace librelog
