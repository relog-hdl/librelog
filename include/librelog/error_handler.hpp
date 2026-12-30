#pragma once

#include "error_handler.h"

#include <string>

namespace librelog
{

template<typename ErrorType>
struct DetailedError final
{
	public:
		ErrorType type;
		std::string detail;
};

} // namespace librelog
