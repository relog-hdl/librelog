#pragma once

#include "interner.h"

#include <unordered_set>

namespace librelog
{

template<typename T>
class Interner final
{
	protected:
		std::unordered_set<T> m_pool;

	public:
		const T* enpool(T obj);
};

} // namespace librelog

#include "interner.hxx"
