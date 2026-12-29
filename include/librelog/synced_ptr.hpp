#pragma once

#include "synced_ptr.h"

#include <functional>
#include <memory>

namespace librelogstd
{

template<typename T>
class synced_ptr final
{
		template<typename U>
		friend class synced_ptr;

		template<typename U>
		friend class weak_synced_ptr;

	protected:
		std::shared_ptr<std::shared_ptr<void>> m_handle;

		std::function<T*(void*)> m_projector;

		explicit synced_ptr(std::shared_ptr<std::shared_ptr<void>> handle, std::function<T*(void*)> projector);

	public:
		synced_ptr() = default;

		template<typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
		explicit synced_ptr(U* ptr = nullptr);

		synced_ptr(std::nullptr_t ptr);

		template<typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
		synced_ptr(const synced_ptr<U>& other);

		template<typename U = T>
		synced_ptr<T> extract(U* new_ptr = nullptr);

		template<typename U = T>
		void reset(U* new_ptr = nullptr);

		void swap(synced_ptr<T>& other) noexcept;

		T* get() const;

		T& operator*() const;

		T* operator->() const;

		explicit operator bool() const;

		template<typename U>
		friend void swap(synced_ptr<U>& a, synced_ptr<U>& b);

		template<typename To, typename From>
		friend synced_ptr<To> static_pointer_cast(const synced_ptr<From>& ptr);

		template<typename To, typename From>
		friend synced_ptr<To> dynamic_pointer_cast(const synced_ptr<From>& ptr);

		template<typename To, typename From>
		friend synced_ptr<To> const_pointer_cast(const synced_ptr<From>& ptr);

		template<typename To, typename From>
		friend synced_ptr<To> reinterpret_pointer_cast(const synced_ptr<From>& ptr);
};

template<typename T>
class weak_synced_ptr final
{
	protected:
		std::weak_ptr<std::shared_ptr<void>> m_handle;

		std::function<T*(void*)> m_projector;

	public:
		weak_synced_ptr() = default;

		weak_synced_ptr(const synced_ptr<T>& ptr);

		template<typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
		weak_synced_ptr(const synced_ptr<U>& ptr);

		template<typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
		weak_synced_ptr(const weak_synced_ptr<U>& ptr);

		synced_ptr<T> lock() const;

		bool expired() const;

		void reset();
};

} // namespace librelogstd

#include "synced_ptr.hxx"
