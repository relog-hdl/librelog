#pragma once

#include "synced_ptr.hpp"

#include <utility>

namespace librelogstd
{

// clang-format off
template<typename T>
synced_ptr<T>::synced_ptr(
	std::shared_ptr<std::shared_ptr<void>> handle,
	std::function<T*(void*)> projector
) :
	m_handle(std::move(handle)),
	m_projector(std::move(projector))
// clang-format on
{
}

// clang-format off
template<typename T>
template<typename U, typename>
synced_ptr<T>::synced_ptr(
	U* ptr
) :
	m_handle(std::make_shared<std::shared_ptr<void>>(std::shared_ptr<T>{ptr})),
	m_projector([](void* raw) -> T* { return static_cast<U*>(raw); })
// clang-format on
{
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
// clang-format off
template<typename T>
synced_ptr<T>::synced_ptr(
	std::nullptr_t ptr
) :
	synced_ptr<T>()
// clang-format on
{
}
#pragma GCC diagnostic pop

// clang-format off
template<typename T>
template<typename U, typename>
synced_ptr<T>::synced_ptr(
	const synced_ptr<U>& other
) :
	m_handle(other.m_handle)
// clang-format on
{
	if(other.m_projector)
	{
		auto prev_proj = other.m_projector;

		// clang-format off
		m_projector = [prev_proj](void* raw) -> T* { return static_cast<T*>(prev_proj(raw)); };
		// clang-format on
	}
}

template<typename T>
template<typename U>
synced_ptr<T>
synced_ptr<T>::extract(U* new_ptr)
{
	if(!m_handle)
	{
		m_handle = std::make_shared<std::shared_ptr<void>>(std::shared_ptr<T>{new_ptr});
		// clang-format off
		m_projector = [](void* raw) -> T* { return static_cast<U*>(raw); };
		// clang-format on
		return synced_ptr{};
	}

	std::shared_ptr<T> replacement{new_ptr};
	std::shared_ptr<void> old_inner_ptr = std::exchange(*m_handle, std::move(replacement));

	std::shared_ptr<std::shared_ptr<void>> old_handle
		= std::make_shared<std::shared_ptr<void>>(std::move(old_inner_ptr));

	synced_ptr<T> extracted_synced_ptr{std::move(old_handle), m_projector};

	// clang-format off
	m_projector = [](void* raw) -> T* { return static_cast<U*>(raw); };
	// clang-format on

	return extracted_synced_ptr;
}

template<typename T>
template<typename U>
void
synced_ptr<T>::reset(U* new_ptr)
{
	if(!m_handle)
		m_handle = std::make_shared<std::shared_ptr<void>>(std::shared_ptr<T>{new_ptr});
	else
		*m_handle = std::move(std::static_pointer_cast<void>(std::shared_ptr<T>{new_ptr}));

	// clang-format off
	m_projector = [](void* raw) -> T* { return static_cast<U*>(raw); };
	// clang-format on
}

template<typename T>
void
synced_ptr<T>::swap(synced_ptr<T>& other) noexcept
{
	if(this == &other)
		return;

	if(m_handle && other.m_handle)
		m_handle->swap(*other.m_handle);
	else if(m_handle && *m_handle)
		other.m_handle = std::make_shared<std::shared_ptr<void>>(std::move(*m_handle));
	else if(other.m_handle && *other.m_handle)
		m_handle = std::make_shared<std::shared_ptr<void>>(std::move(*other.m_handle));

	m_projector.swap(other.m_projector);
}

template<typename T>
T*
synced_ptr<T>::get() const
{
	if(!m_handle || !(*m_handle) || !m_projector)
		return nullptr;

	return m_projector(m_handle->get());
}

template<typename T>
T&
synced_ptr<T>::operator*() const
{
	return *get();
}

template<typename T>
T*
synced_ptr<T>::operator->() const
{
	return get();
}

// clang-format off
template<typename T>
synced_ptr<T>::operator bool() const
// clang-format on
{
	return get() != nullptr;
}

// clang-format off
template<typename T>
weak_synced_ptr<T>::weak_synced_ptr(
	const synced_ptr<T>& ptr
) :
	m_handle(ptr.m_handle),
	m_projector(ptr.m_projector)
// clang-format on
{
}

// clang-format off
template<typename T>
template<typename U, typename>
weak_synced_ptr<T>::weak_synced_ptr(
	const synced_ptr<U>& ptr
) :
	weak_synced_ptr(synced_ptr<T>(ptr))
// clang-format on
{
}

// clang-format off
template<typename T>
template<typename U, typename>
weak_synced_ptr<T>::weak_synced_ptr(
	const weak_synced_ptr<U>& ptr
) :
	m_handle(ptr.m_handle)
// clang-format on
{
	if(ptr.m_projector)
	{
		auto prev_proj = ptr.m_projector;

		// clang-format off
		m_projector = [prev_proj](void* raw) -> T* { return static_cast<T*>(prev_proj(raw)); };
		// clang-format on
	}
}

template<typename T>
synced_ptr<T>
weak_synced_ptr<T>::lock() const
{
	auto handle = m_handle.lock();

	if(!handle)
		return synced_ptr<T>{};

	return synced_ptr<T>{std::move(handle), m_projector};
}

template<typename T>
bool
weak_synced_ptr<T>::expired() const
{
	auto handle = m_handle.lock();

	if(!handle || !(*handle) || !m_projector)
		return true;

	return m_projector(handle->get()) == nullptr;
}

template<typename T>
void
weak_synced_ptr<T>::reset()
{
	m_handle.reset();
	m_projector = nullptr;
}

template<typename T>
void
swap(synced_ptr<T>& a, synced_ptr<T>& b)
{
	a.swap(b);
}

template<typename To, typename From>
librelogstd::synced_ptr<To>
static_pointer_cast(const librelogstd::synced_ptr<From>& ptr)
{
	if(!ptr.m_handle)
		return librelogstd::synced_ptr<To>{};

	auto prev_proj = ptr.m_projector;

	// clang-format off
	return librelogstd::synced_ptr<To>{
		ptr.m_handle,
		[prev_proj](void* raw) -> To*
		{
			return static_cast<To*>(prev_proj(raw));
		}
	};
	// clang-format on
}

template<typename To, typename From>
librelogstd::synced_ptr<To>
dynamic_pointer_cast(const librelogstd::synced_ptr<From>& ptr)
{
	if(!ptr.m_handle)
		return librelogstd::synced_ptr<To>{};

	auto prev_proj = ptr.m_projector;

	// clang-format off
	return librelogstd::synced_ptr<To>{
		ptr.m_handle,
		[prev_proj](void* raw) -> To*
		{
			return dynamic_cast<To*>(prev_proj(raw));
		}
	};
	// clang-format on
}

template<typename To, typename From>
librelogstd::synced_ptr<To>
const_pointer_cast(const librelogstd::synced_ptr<From>& ptr)
{
	if(!ptr.m_handle)
		return librelogstd::synced_ptr<To>{};

	auto prev_proj = ptr.m_projector;

	// clang-format off
	return librelogstd::synced_ptr<To>{
		ptr.m_handle,
		[prev_proj](void* raw) -> To*
		{
			return const_cast<To*>(prev_proj(raw));
		}
	};
	// clang-format on
}

template<typename To, typename From>
librelogstd::synced_ptr<To>
reinterpret_pointer_cast(const librelogstd::synced_ptr<From>& ptr)
{
	if(!ptr.m_handle)
		return librelogstd::synced_ptr<To>{};

	auto prev_proj = ptr.m_projector;

	// clang-format off
	return librelogstd::synced_ptr<To>{
		ptr.m_handle,
		[prev_proj](void* raw) -> To*
		{
			return reinterpret_cast<To*>(prev_proj(raw));
		}
	};
	// clang-format on
}

template<typename T, typename U>
bool
operator==(const librelogstd::synced_ptr<T>& lhs, const librelogstd::synced_ptr<U>& rhs) noexcept
{
	return lhs.get() == rhs.get();
}

template<typename T, typename U>
auto
operator<=>(const librelogstd::synced_ptr<T>& lhs, const librelogstd::synced_ptr<U>& rhs) noexcept
{
	return std::compare_three_way{}(lhs.get(), rhs.get());
}

template<typename T>
bool
operator==(const librelogstd::synced_ptr<T>& lhs, std::nullptr_t) noexcept
{
	return lhs.get() == nullptr;
}

template<typename T>
auto
operator<=>(const librelogstd::synced_ptr<T>& lhs, std::nullptr_t) noexcept
{
	return std::compare_three_way{}(lhs.get(), static_cast<T*>(nullptr));
}

template<typename T, typename... Args>
librelogstd::synced_ptr<T>
make_synced(Args&&... args)
{
	return librelogstd::synced_ptr<T>(new T(std::forward<Args>(args)...));
}

} // namespace librelogstd
