#pragma once

#include "interner.hpp"

namespace librelog
{

template<typename T>
const T*
Interner<T>::enpool(T obj)
{
	if(!m_pool.contains(obj))
		m_pool.emplace(obj);

	return &(*m_pool.find(obj));
}

} // namespace librelog
