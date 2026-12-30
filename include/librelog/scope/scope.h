#pragma once

namespace librelog::scope
{

struct RelogScope;

struct IRelogScopeVisitor;

enum RelogScopeType
{
	Type_RelogScope
};

// Intentional catch-all for unknown scope types
template<typename T>
struct CompileTypeToRelogScopeType_;

template<>
struct CompileTypeToRelogScopeType_<RelogScope>
{
		static constexpr RelogScopeType value = RelogScopeType::Type_RelogScope;
};

template<typename T>
inline constexpr RelogScopeType CompileTypeToRelogScopeType = CompileTypeToRelogScopeType_<T>::value;

} // namespace librelog::scope
