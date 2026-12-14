#pragma once

#include <memory>

namespace librelogstd
{

template<typename T>
using temp_ptr = std::unique_ptr<T, decltype([](T*) {})>;

} // namespace librelogstd
